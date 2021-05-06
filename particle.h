#ifndef __PARTICLE_H__
#define __PARTICLE_H__

#include "vec.h"



class Particle
{
public:
	Vec3d position;
	Vec3d velocity;
	Vec3d force;
	double mass;
	Particle() 
		:force((Vec3d(0, 0, 0))), mass(1)
	{
		double r1 = static_cast <double> (rand()) / (static_cast <double> (RAND_MAX)) - 0.5;
		double r2 = static_cast <double> (rand()) / (static_cast <double> (RAND_MAX)) - 0.5;
		double r3 = 0.5;
		r1 /= 3.0; r2 /= 3.0;
		double v1 = static_cast <double> (rand()) / (static_cast <double> (RAND_MAX)) - 0.5;
		double v2 = static_cast <double> (rand()) / (static_cast <double> (RAND_MAX)) - 0.5;
		double v3 = static_cast <double> (rand()) / (static_cast <double> (RAND_MAX)) ;
		v3 /= 2.0;
		position = Vec3d(r1, r2, r3);
		velocity = Vec3d(v1, v2, v3);
	}
	Particle(const Vec3d& position, const Vec3d& velocity, const Vec3d& force, float mass = 1)
		:position(position), velocity(velocity), force(force), mass(mass)
	{
	}
};


#endif	// __PARTICLE_H__
