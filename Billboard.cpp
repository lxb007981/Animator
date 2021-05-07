#include <FL/gl.h>
#include"mat.h"
#include"vec.h"
#include <cmath>
#include "camera.h"


Vec3f  cross(float x1,float y1,float z1,float x2,float y2,float z2) {

	Vec3f a = { y1 * z2 - y2 * z1, z1 * x2 - z2 * x1, x1 * y2 - x2 * y1 };
	return a;
}

double dot(Vec3f a, Vec3f b) {
	double m = a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
	return m;
}
void l3dBillboardGetUpRightVector(float* up, float* right) {

	GLdouble m[16];
	glGetDoublev(GL_MODELVIEW_MATRIX, m);

	right[0] = m[0];
	right[1] = m[4];
	right[2] = m[8];

	up[0] = m[1];
	up[1] = m[5];
	up[2] = m[9];
}

void BillboardSphericalBegin(Camera* camera, Vec3f wP) {

	Vec3f lookAt = {0.0,0.0,1.0}, objToCamProj, objToCam, up;
	Vec3f cam = camera->getPosition();

	double cosine;

	objToCamProj[0] = cam[0] - wP[0];
	objToCamProj[1] = 0;
	objToCamProj[2] = cam[2] - wP[2];

	objToCamProj.normalize();
	
	up = cross(lookAt[0], lookAt[1], lookAt[2], objToCamProj[0], objToCamProj[1], objToCamProj[2]);
	cosine = dot(lookAt, objToCamProj);
	if ((cosine < 0.9999) && (cosine > -0.9999))
		glRotatef(acos(cosine) * 180 / 3.1415926, up[0], up[1], up[2]);
	
	objToCam[0] = cam[0] - wP[0];
	objToCam[1] = cam[1] - wP[1];
	objToCam[2] = cam[2] - wP[2];
	objToCam.normalize();
	cosine = dot(objToCamProj, objToCam);

	if ((cosine < 0.9999) && (cosine > -0.9999))
		if (objToCam[1] < 0)
			glRotatef(acos(cosine) * 180 / 3.1415926, 1, 0, 0);
		else
			glRotatef(acos(cosine) * 180 / 3.1415926, -1, 0, 0);

}