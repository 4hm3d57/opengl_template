#include "../include/headers/shaders.h"

void load_shaders(const char *vert_path, const char *frag_path, unsigned int &shader_program) {
  std::ifstream vert_file(vert_path);
  if (!vert_file.is_open()) {
    std::cerr << "Failed to open vertex shader file" << std::endl;
    return;
  }

  std::stringstream vert_stream;
  vert_stream << vert_file.rdbuf();
  std::string vert_code = vert_stream.str();
  const char* vShaderCode = vert_code.c_str();

  std::ifstream frag_file(frag_path);
  if (!frag_file.is_open()) {
    std::cerr << "Failed to open fragment shader file" << std::endl;
    return;
  }

  std::stringstream frag_stream;
  frag_stream << frag_file.rdbuf();
  std::string frag_code = frag_stream.str();
  const char* fShaderCode = frag_code.c_str();

  unsigned int vertex_shader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertex_shader, 1, &vShaderCode, NULL);
  glCompileShader(vertex_shader);

  int success;
  char infolog[512];
  glGetShaderiv(vertex_shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(vertex_shader, 512, nullptr, infolog);
    std::cerr << "Failed to compile vertex shader: " << infolog << std::endl;
  }

  unsigned int fragment_shader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragment_shader, 1, &fShaderCode, NULL);
  glCompileShader(fragment_shader);

  glGetShaderiv(fragment_shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    glGetShaderInfoLog(fragment_shader, 512, nullptr, infolog);
    std::cerr << "Failed to compile fragment shader: " << infolog << std::endl;
  }

  shader_program = glCreateProgram();
  glAttachShader(shader_program, vertex_shader);
  glAttachShader(shader_program, fragment_shader);
  glLinkProgram(shader_program);

  glGetProgramiv(shader_program, GL_LINK_STATUS, &success);
  if (!success) {
    glGetProgramInfoLog(shader_program, 512, nullptr, infolog);
    std::cout << "Failed to link program: " << infolog << std::endl;
  }

  glDeleteShader(vertex_shader);
  glDeleteShader(fragment_shader);
}

void setup_vbo(buff_obj &obj, float *vertices, size_t vert_size) {
  glGenVertexArrays(1, &obj.vao);
  glBindVertexArray(obj.vao);

  glGenBuffers(1, &obj.vbo);
  glBindBuffer(GL_ARRAY_BUFFER, obj.vbo);
  glBufferData(GL_ARRAY_BUFFER, vert_size, vertices, GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);
  
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);
}
