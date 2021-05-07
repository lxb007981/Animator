#include "tga.h"



bool LoadTGATEX(tga* tex, char* filename) {

	GLubyte Theader[12] = { 0,0,2,0,0,0,0,0,0,0,0,0 };
	GLubyte compare[12];

	GLubyte header[6];
	unsigned int bytePerPixel;
	unsigned int pathSize;
	unsigned int temp;
	unsigned int t = GL_RGBA;
	FILE* file = fopen(filename, "rb");
	if (file == NULL || fread(compare, 1, sizeof(compare), file) != sizeof(compare) || memcmp(Theader, compare, sizeof(Theader)) != 0 || fread(header, 1, sizeof(header), file) != sizeof(header))
	{
	
		if (file == nullptr)
			return false;
		fclose(file);
		return false;
	
	
	}
	tex->width = header[1] * 256 + header[0];
	tex->height = header[3] * 256 + header[2];

	if ((header[4] != 24 && header[4] != 32) || tex->height <= 0 || tex->width <= 0) { 
		fclose(file);
		return false;
	}
	tex->pdepth = header[4];
	bytePerPixel = tex->pdepth / 8;
	pathSize = bytePerPixel * tex->width * tex->height;
	tex->p_w_picpathData = (GLubyte*)malloc(pathSize);

	if (tex->p_w_picpathData == nullptr || fread(tex->p_w_picpathData, 1, pathSize, file) != pathSize) {
	
		if (tex->p_w_picpathData != nullptr)
			free(tex->p_w_picpathData);
		fclose(file);
		return false;
	}
	int p = (int)pathSize;
	for (unsigned int  i = 0; i<p; i += bytePerPixel)      

	{                                                     
		temp = tex->p_w_picpathData[i];                         
		tex->p_w_picpathData[i] = tex->p_w_picpathData[i + 2];    
		tex->p_w_picpathData[i + 2] = temp;                     

	}



	fclose(file);


	return true;
}