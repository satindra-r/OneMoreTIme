// https://www.glfw.org/docs/latest/quick_guide.html
// https://antongerdelan.net/opengl/hellotriangle.html

#define GLFW_INCLUDE_NONE

#include "game.hh"
#include "shaderLoader.hh"
#include "GLFW/glfw3.h"

#include <iostream>

int main() {
	// Gnome knows best
	glfwInitHint(GLFW_WAYLAND_PREFER_LIBDECOR, GLFW_TRUE);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
	// Cuckbook?
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	// TODO allocator stuffs

	if (!glfwInit()) {
		std::cerr << "What." << std::endl;
		std::cerr << "GLFW died" << std::endl;
	}

	Game game(800, 450, "OneMoreTIme");
	game.run();
	glfwTerminate();
}
