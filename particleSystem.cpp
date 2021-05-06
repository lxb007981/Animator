#pragma warning(disable : 4786)

#include "particleSystem.h"


#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <math.h>
#include <limits.h>
#include "modelerglobals.h"
#include "modelerapp.h"
#include "modelerdraw.h"

/***************
 * Constructors
 ***************/

ParticleSystem::ParticleSystem(int numParticles) 
	:bake_fps(30), bake_start_time(-1), bake_end_time(-1), simulate(false), dirty(false), n(numParticles)
{
	// TODO
	particles.reserve(n);
	
	for (size_t i = 0; i < n; i++)
	{
		particles.push_back(Particle());
	}
}





/*************
 * Destructor
 *************/

ParticleSystem::~ParticleSystem() 
{
	// TODO

}


/******************
 * Simulation fxns
 ******************/

/** Start the simulation */
void ParticleSystem::startSimulation(float t)
{
    
	// TODO
	bake_start_time = t;
	clearBaked();
	// These values are used by the UI ...
	// -ve bake_end_time indicates that simulation
	// is still progressing, and allows the
	// indicator window above the time slider
	// to correctly show the "baked" region
	// in grey.
	bake_end_time = -1;
	simulate = true;
	dirty = true;

}

/** Stop the simulation */
void ParticleSystem::stopSimulation(float t)
{
    
	// TODO
	bake_end_time = t;
	// These values are used by the UI
	simulate = false;
	dirty = true;

}

/** Reset the simulation */
void ParticleSystem::resetSimulation(float t)
{
    
	// TODO
	resetParticles();
	bake_end_time = -1;
	// These values are used by the UI
	simulate = false;
	dirty = true;

}

/** Compute forces and update particles **/
void ParticleSystem::computeForcesAndUpdateParticles(float t)
{
	if (n != VAL(PARTICLE_COUNT)) {
		n = VAL(PARTICLE_COUNT);
		particles.resize(n);
	}
	computeForces(t);
	int frameIndex = t * bake_fps; // no.x frame
	if (cachedPosition.size() < frameIndex + 1) {
		cachedPosition.resize(frameIndex + 1);
	}
	if (cachedPosition[frameIndex].size() < n) {
		cachedPosition[frameIndex].resize(n);
	}
	for (size_t i = 0; i < n; i++){
		Particle& p = particles[i];
		p.position += p.velocity * deltaT;
		p.velocity += p.force / p.mass * deltaT;
		cachedPosition[frameIndex][i] = p.position;
		if (p.position[0] > 6 || p.position[3] > 6) {
			double r1 = static_cast <double> (rand()) / (static_cast <double> (RAND_MAX)) - 0.5;
			double r2 = static_cast <double> (rand()) / (static_cast <double> (RAND_MAX)) - 0.5;
			double r3 = 0.5;
			r1 /= 3.0; r2 /= 3.0;
			double v1 = static_cast <double> (rand()) / (static_cast <double> (RAND_MAX)) - 0.5;
			double v2 = static_cast <double> (rand()) / (static_cast <double> (RAND_MAX)) - 0.5;
			double v3 = static_cast <double> (rand()) / (static_cast <double> (RAND_MAX));
			v3 /= 2.0;
			p.position = Vec3d(r1, r2, r3);
			p.velocity = Vec3d(v1, v2, v3);
		}
	}
	// TODO
}

/** Render particles */
void ParticleSystem::drawParticles(float t, Mat4d cameraMatrix)
{

	if (!simulate && (t < bake_start_time || bake_end_time == -1 || t > bake_end_time)) {
		return;
	}
	//if (simulate) {
		//bakeParticles(t);
	//}
	if (cachedPosition.empty()) {
		return;
	}
	int frameIndex = t * bake_fps; // no.x frame
	Vec3d p;
	Vec3d worldPoint;
	for (size_t i = 0; i < n; i++)
	{
		p = cachedPosition[frameIndex][i];
		//worldPoint = cameraMatrix.inverse() * getModelViewMatrix() * p;
		glPushMatrix();
			glTranslated(p[0], p[1], p[2]);
			drawSphere(0.1);
		glPopMatrix();
	}
	
	// TODO
}
void ParticleSystem::drawParticles(float t)
{

	if (!simulate && (t < bake_start_time || bake_end_time == -1 || t > bake_end_time)) {
		return;
	}
	//if (simulate) {
		//bakeParticles(t);
	//}
	if (cachedPosition.empty()) {
		return;
	}
	int frameIndex = t * bake_fps; // no.x frame
	Vec3d p;
	for (size_t i = 0; i < n; i++)
	{
		p = cachedPosition[frameIndex][i];
		glPushMatrix();
		glTranslated(p[0], p[1], p[2]);
		drawSphere(0.1);
		glPopMatrix();
	}

	// TODO
}





/** Adds the current configuration of particles to
  * your data structure for storing baked particles **/
void ParticleSystem::bakeParticles(float t) 
{
	computeForcesAndUpdateParticles(t);
	// TODO
}

/** Clears out your data structure of baked particles */
void ParticleSystem::clearBaked()
{
	cachedPosition.clear();
	// TODO
}

void ParticleSystem::computeForces(double t)
{
	for (auto& p : particles) {
		p.force = Vec3d(1.0, 0.0, 0.8); //wind and gravity
		p.force -= prod(p.velocity, p.velocity) * airResistance; // air resistance
	}
}

void ParticleSystem::resetParticles()
{
	for (auto& p : particles) {
		p.position = Vec3d(0, 0, 0);
		p.velocity = Vec3d(0, 0, 0);
		p.force = Vec3d(0, 0, 0);
	}
}





