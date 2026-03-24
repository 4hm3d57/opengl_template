#ifndef SHADERS_H
#define SHADERS_H

#include "../glad/glad.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

typedef struct {
  unsigned int vao;
  unsigned int vbo;
} buff_obj;

void load_shaders(const char *vert_path, const char *frag_path, unsigned int &shader_program);
void setup_vbo(buff_obj &obj, float *vertices, size_t vert_size);


#endif
