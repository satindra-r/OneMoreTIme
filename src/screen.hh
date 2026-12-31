#pragma once
#include "renderable.hh"

#include <set>
#include <SFML/Graphics.hpp>

class Screen {
public:
	std::pmr::multiset<std::unique_ptr<Renderable>, RenderableComparator> renderables;

	Screen() = default;

	explicit Screen(std::vector<std::unique_ptr<Renderable>> elements) {
		renderables.insert(std::make_move_iterator(elements.begin()), std::make_move_iterator(elements.end()));
	}

	void render(sf::RenderWindow& window) const {
		for (const auto& r : renderables) {
			window.draw(*r);
		}
	}
};
