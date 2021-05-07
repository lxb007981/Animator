// customdraw.h

// Contains object and routines related to rendering things

#ifndef CUSTOMDRAW_H
#define CUSTOMDRAW_H

#include <FL/gl.h>
#include <cstdio>

#include "modelerglobals.h"
#include "marchingCube.h"
// Draw a cylinder with two circles capping the two wnds of cylinder 
void drawCappedCylinder(double h, double r1, double r2);

void positionLightSource(GLdouble xlight, GLdouble ylight, GLdouble zlight, GLdouble intensity);

void loadTextureImage(char* iname); //call it before drawTorus()

void loadTextureImageLarge(char* iname); //call it before skyBox()

void drawTorus(double Radius = 5, double TubeRadius = 1, int numSegSides = 20, int numSeg = 30);

void drawSkyBox1();
void drawSkyBox2();
void drawSkyBox3();
void drawSkyBox4();
void drawSkyBox5();
void drawSkyBox6();
void unbindTexture();
#endif