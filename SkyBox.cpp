#include"SkyBox.h"
#include <FL/gl.h>
#include"camera.h"
#include <gl/glu.h>
#include <iostream>
#include "modelerview.h"
#include "modelerapp.h"
#include "modelerdraw.h"


void SkyBox::CreateSkyBox(const char* image) {

	int width, height, nrChannels;
	unsigned char* data = stbi_load(image, &width, &height, &nrChannels, 0);
	GLuint textureID;
	glGenTextures(1, &textureID);

	
	glBindTexture(GL_TEXTURE_2D, textureID);

	
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

}

