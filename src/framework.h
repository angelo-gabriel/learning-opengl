#pragma once

#include <GL/glew.h>
#include <string>

std::string readFile(const char* filePath);

GLuint compileShader(GLenum type, const std::string& source);

GLuint createShaderProgram(const char* vertPath, const char* fragPath);