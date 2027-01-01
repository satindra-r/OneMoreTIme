#pragma once

#include "shaderLoader.hh"
#include "GLFW/glfw3.h"

#include <string>
#include <glad/gl.h>

class Game {
	GLFWwindow* window;
	ShaderLoader shaderLoader;
	GLuint vao;

public:
	Game(int width, int height, const std::string& title) {
		glfwWindowHint(GLFW_DOUBLEBUFFER, GLFW_TRUE);
		window = glfwCreateWindow(640, 480, title.c_str(), NULL, NULL);
		glfwMakeContextCurrent(window);
		gladLoadGL(glfwGetProcAddress);
		glfwSetKeyCallback(window, keyCallback);

		glfwGetFramebufferSize(window, &width, &height);
		glViewport(0, 0, width, height);

		shaderLoader.loadShaders({"shader"});
	}

	void run() {
		setup();

		while (!glfwWindowShouldClose(window)) {
			glfwPollEvents();

			glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

			render();
			glfwSwapBuffers(window);
		}
	}

private:
	static void keyCallback(GLFWwindow* window, int key, int scancode, int action, int mods) {
		if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
			glfwSetWindowShouldClose(window, GLFW_TRUE);
		}
	}

	void setup() {
		float points[] = {
			0.0f,  0.5f,  0.0f, // x,y,z of first point.
			0.5f,  -0.5f, 0.0f, // x,y,z of second point.
			-0.5f, -0.5f, 0.0f	// x,y,z of third point.
		};

		// VBO setup
		GLuint vbo = 0;
		glGenBuffers(1, &vbo);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glBufferData(GL_ARRAY_BUFFER, 9 * sizeof(float), points, GL_STATIC_DRAW);

		// VAO setup
		vao = 0;
		glGenVertexArrays(1, &vao);
		glBindVertexArray(vao);
		glEnableVertexAttribArray(0);
		glBindBuffer(GL_ARRAY_BUFFER, vbo);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, NULL);
	}

	void render() const {
		glUseProgram(shaderLoader.getShader("shader"));
		glBindVertexArray(vao);
		glDrawArrays(GL_TRIANGLES, 0, 3);
	}
};