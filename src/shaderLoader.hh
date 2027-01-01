#pragma once

#include "glad/gl.h"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <X11/Xlib.h>

class ShaderLoader {
	std::pmr::map<std::string, GLuint> loadedShaders;

public:
	bool loadShaders(const std::vector<std::string>& shaders) {
		for (const auto& name : shaders) {
			std::ifstream vsfile(std::string(SHADER_DIR) + name + ".vs", std::ios::binary);
			if (!vsfile) {
				std::cerr << "Could not open file " << std::string(SHADER_DIR) + name << ".vs" << std::endl;
				return false;
			}
			std::ostringstream fragmentShaderBuffer;
			fragmentShaderBuffer << vsfile.rdbuf();
			const std::string vertexShaderStr = fragmentShaderBuffer.str();
			const char* vertexShader = vertexShaderStr.c_str();
			GLuint vs = glCreateShader(GL_VERTEX_SHADER);
			glShaderSource(vs, 1, &vertexShader, nullptr);
			glCompileShader(vs);
			GLint success;
			glGetShaderiv(vs, GL_COMPILE_STATUS, &success);
			if (!success) {
				char infoLog[512];
				glGetShaderInfoLog(vs, 512, nullptr, infoLog);
				std::cerr << "Vertex shader " << name << ".vs compilation failed:\n" << infoLog << std::endl;
				glDeleteShader(vs);
				return false;
			}

			std::ifstream fsfile(std::string(SHADER_DIR) + name + ".fs", std::ios::binary);
			if (!fsfile) {
				std::cerr << "Could not open file " << name << ".fs" << std::endl;
				return false;
			}
			std::ostringstream vertShaderBuffer;
			vertShaderBuffer << fsfile.rdbuf();
			const std::string fragShaderStr = vertShaderBuffer.str();
			const char* fragShader = fragShaderStr.c_str();
			GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
			glShaderSource(fs, 1, &fragShader, nullptr);
			glCompileShader(fs);
			glGetShaderiv(fs, GL_COMPILE_STATUS, &success);
			if (!success) {
				char infoLog[512];
				glGetShaderInfoLog(fs, 512, nullptr, infoLog);
				std::cerr << "Fragment shader " << name << ".fs compilation failed:\n" << infoLog << std::endl;
				glDeleteShader(vs);
				glDeleteShader(fs);
				return false;
			}

			GLuint shaderProgram = glCreateProgram();
			glAttachShader(shaderProgram, fs);
			glAttachShader(shaderProgram, vs);
			glLinkProgram(shaderProgram);
			glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
			if (!success) {
				char infoLog[512];
				glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
				std::cerr << "Shader program" << name << " linking failed:\n" << infoLog << std::endl;
				glDeleteProgram(shaderProgram);
				glDeleteShader(vs);
				glDeleteShader(fs);

				return false;
			}
			glDeleteShader(vs);
			glDeleteShader(fs);

			loadedShaders.emplace(name, shaderProgram);
		}
		return True;
	}

	GLuint getShader(const std::string& name) const {
		return loadedShaders.at(name);
	}
};