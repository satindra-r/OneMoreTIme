#include <raylib-cpp.hpp>

int main() {
    raylib::Window window(800, 450, "OneMoreTime");
    window.SetTargetFPS(30);

    while (!raylib::Window::ShouldClose()) {
        window.BeginDrawing();
        window.ClearBackground(RAYWHITE);
        DrawText("Hello World!", 320, 200, 30, DARKGRAY);
        window.EndDrawing();
    }
}
