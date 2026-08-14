#include <GL/glew.h>
#include <GL/freeglut.h>
#include <iostream>

#include "framework.h"

GLuint shaderProgram;

void initializeProgram()
{
	shaderProgram = createShaderProgram("src/shaders/shader.vert", "src/shaders/shader.frag");
}

const float vertexData[] = {
	 0.0f,    0.5f, 0.0f, 1.0f,
	 0.5f, -0.366f, 0.0f, 1.0f,
	-0.5f, -0.366f, 0.0f, 1.0f,
	 1.0f,    0.0f, 0.0f, 1.0f,
	 0.0f,    1.0f, 0.0f, 1.0f,
	 0.0f,    0.0f, 1.0f, 1.0f,
};

GLuint vertexBufferObject;
GLuint vao;

void initializeVertexBuffer()
{
	glGenBuffers(1, &vertexBufferObject);

	glBindBuffer(GL_ARRAY_BUFFER, vertexBufferObject);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertexData), vertexData, GL_STATIC_DRAW);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void init()
{
	initializeProgram();
	initializeVertexBuffer();

	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);
}

void display()
{
	glClear(GL_COLOR_BUFFER_BIT);

	glUseProgram(shaderProgram);

	glBindBuffer(GL_ARRAY_BUFFER, vertexBufferObject);
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);
	glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 0, 0);
	glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 0, (void*)48);

	glDrawArrays(GL_TRIANGLES, 0, 3);

	glDisableVertexAttribArray(0);
	glDisableVertexAttribArray(1);

	glUseProgram(0);

	glutSwapBuffers();
}

int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(640, 480);
	glutCreateWindow("OpenGL + FreeGLUT");

	if (glewInit() != GLEW_OK)
	{
		std::cerr << "Erro ao inicializar GLEW!\n";
		exit(1);
	}

	init();

	glutDisplayFunc(display);

	glutMainLoop();
	return 0;
}