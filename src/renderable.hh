#pragma once
#include <SFML/Graphics.hpp>

enum class RenderPosition {
	background = 0,
	foreground = 1,
	effect = 2,
};

class Renderable : public sf::Drawable, public sf::Transformable {
public:
	RenderPosition renderPosition = RenderPosition::foreground;
};

struct RenderableComparator {
	bool operator()(const std::unique_ptr<Renderable>& r1, const std::unique_ptr<Renderable>& r2) const {
		return r1->renderPosition > r2->renderPosition;
	}
};
