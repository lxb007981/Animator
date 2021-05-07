#pragma once
#ifndef TGA_H  

#define TGA_H  




#include <iostream>  
#include <FL/gl.h>


using namespace std;


class tga
{
public:
    GLubyte* p_w_picpathData;

    unsigned int  pdepth;
    
    unsigned int  width; 

    unsigned int  height;
    unsigned int  textureID;  

   
};
bool LoadTGATEX(tga* tex, char* file);
#endif