#include "framework.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

std::string readFile(const char* filePath)
{
	std::ifstream file(filePath);
	if (!file.is_open())
	{
		std::cerr << "[Erro] Nao foi possivel abrir o arquivo: " << filePath << "\n";
		return "";
	}
	std::stringstream buffer;
	buffer << file.rdbuf();
	return buffer.str();
}

GLuint compileShader(GLenum type, const std::string& source) {
    if (source.empty()) {
        std::cerr << "[Erro] Codigo-fonte do shader vazio!\n";
        return 0;
    }

    GLuint shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        GLint logLength = 0;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        std::vector<char> infoLog(logLength);
        glGetShaderInfoLog(shader, logLength, nullptr, infoLog.data());

        std::string shaderTypeStr = (type == GL_VERTEX_SHADER) ? "VERTEX" : "FRAGMENT";
        std::cerr << "[Erro de Compilacao - " << shaderTypeStr << "]:\n"
            << infoLog.data() << "\n";
    }

    return shader;
}

GLuint createShaderProgram(const char* vertPath, const char* fragPath) {
    std::string vertCode = readFile(vertPath);
    std::string fragCode = readFile(fragPath);

    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertCode);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragCode);

    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        GLint logLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &logLength);
        std::vector<char> infoLog(logLength);
        glGetProgramInfoLog(program, logLength, nullptr, infoLog.data());
        std::cerr << "[Erro de Linkagem do Programa]:\n" << infoLog.data() << "\n";
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}