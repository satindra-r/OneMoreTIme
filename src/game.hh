#pragma once

#include <SFML/Graphics.hpp>

#include <string>

#include "screen.hh"
#include "textRenderable.hh"

class Game {
public:
	Game(unsigned width, unsigned height, const std::string& title)
		: window(sf::VideoMode({width, height}), title), dMono(ASSET_DIR "DepartureMono-Regular.otf") {
		currScreen = std::make_unique<Screen>(Screen());
		sf::Text hello(dMono, "Hello World!", 33);
		hello.setFillColor(sf::Color(80, 80, 80));
		hello.setPosition({300.f, 200.f});
		currScreen->renderables.insert(std::make_unique<TextRenderable>(hello));
		window.setFramerateLimit(30);
	}

	void run() {
		while (window.isOpen()) {
			handleEvents();
			if (window.isOpen()) {
				render();
			}
		}
	}

private:
	void handleEvents() {
		while (const auto event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				window.close();
			}
		}
	}

	void render() {
		window.clear(sf::Color(245, 245, 245));
		currScreen->render(window);
		window.display();
	}

	sf::RenderWindow window;
	std::unique_ptr<Screen> currScreen;
	sf::Font dMono;
};
