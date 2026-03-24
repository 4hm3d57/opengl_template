#include "../include/glad/glad.h"
#include <GLFW/glfw3.h>
#include "../include/headers/shaders.h"
#include <iostream>

const int win_width = 800;
const int win_height = 600;

void quit_window_input(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
    std::cout << "Quitting..." << std::endl;
  }
}


void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}


int main() {
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window = glfwCreateWindow(win_width, win_height, "tutorial", NULL, NULL);
  if (window == NULL) {
    std::cout << "Failed to load window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);


  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cout << "glad failed" << std::endl;
    return -1;
  }

  glViewport(0, 0, win_width, win_height);

  unsigned int shader_program;
  buff_obj obj;

  float vertices[] = {
      0.0f, 0.5f, 0.0f, 1.0f, 0.0f, 0.0f,
      0.5f, -0.5f, 0.0f, 0.0f, 1.0f, 0.0f,
      -0.5f, -0.5f, 0.0f, 0.0f, 0.0f, 1.0f
  };

  load_shaders("shaders/shader.vert", "shaders/shader.frag", shader_program);
  setup_vbo(obj, vertices, sizeof(vertices));

  while (!glfwWindowShouldClose(window)) {
    quit_window_input(window);

    glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glUseProgram(shader_program);
    glBindVertexArray(obj.vao);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();
  return 0;
}
