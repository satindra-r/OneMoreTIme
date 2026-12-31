#include <SFML/Graphics.hpp>
#include <string>

class Game {
public:
    Game(unsigned width, unsigned height, const std::string& title)
        : window(sf::VideoMode({width, height}), title),
          font(ASSET_DIR "DepartureMono-Regular.otf"),
          hello(font, "Hello World!", 33)
    {
        window.setFramerateLimit(30);
        hello.setFillColor(sf::Color(80, 80, 80));
        hello.setPosition({300.f, 200.f});
    }

    void run() {
        while (window.isOpen()) {
            handleEvents();
            if (window.isOpen())
                render();
        }
    }

private:
    void handleEvents() {
        while (const auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
        }
    }

    void render() {
        window.clear(sf::Color(245, 245, 245));
        window.draw(hello);
        window.display();
    }

    sf::RenderWindow window;
    sf::Font font;
    sf::Text hello;
};

int main() {
    Game game(800, 450, "OneMoreTIme");
    game.run();
}
