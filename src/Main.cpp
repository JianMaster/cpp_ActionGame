#include "raylib.h"
#include <string>
using std::string;

constexpr int SCREEN_WIDTH = 1280;
constexpr int SCREEN_HEIGHT = 720;

int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "ActionGame");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        string text = "CurFps:" + std::to_string(GetFPS());

        DrawFPS(0, 0);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}