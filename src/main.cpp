#include <raylib-cpp.hpp>

class Game {
public:
    raylib::Window window;

    Game(int width, int height, const std::string& title)
        : window(width, height, title) {
        window.SetTargetFPS(30);
    }

    void render() {
        window.BeginDrawing();
        window.ClearBackground(RAYWHITE);
        DrawText("Hello World!", 320, 200, 30, DARKGRAY);
        window.EndDrawing();
    }

    void run() {
        while (!raylib::Window::ShouldClose()) {
            render();
        }
    }
};

int main() {
    Game g = Game(800, 450, "OneMoreTIme");
    g.run();
}
