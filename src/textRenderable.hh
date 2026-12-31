#pragma once

#include "renderable.hh"

#include <SFML/Graphics.hpp>

class TextRenderable : public Renderable {
	sf::Text text;

protected:
	void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
		states.transform *= getTransform();
		target.draw(text, states);
	}

public:
	TextRenderable(sf::Text val) : text(std::move(val)) {
		setPosition(text.getPosition());
		setRotation(text.getRotation());
		setScale(text.getScale());
		setOrigin(text.getOrigin());

		text.setPosition({0.f, 0.f});
		text.setRotation(sf::Angle::Zero);
		text.setScale({1.f, 1.f});
		text.setOrigin({0.f, 0.f});
	}
};