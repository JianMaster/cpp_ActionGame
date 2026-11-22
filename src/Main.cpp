#include "raylib.h"
#include <algorithm>
#include <string>
using std::string;

constexpr int SCREEN_WIDTH = 1280;
constexpr int SCREEN_HEIGHT = 720;
constexpr float FIXED_DELTA_TIME = 0.02f;
constexpr float FIXED_DELTA_TIME_LIMIT = 0.25f;

int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "ActionGame");
    SetTargetFPS(60);

    float accumulator = 0; // fixedTime 

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        accumulator = std::min(accumulator + dt, FIXED_DELTA_TIME_LIMIT);
        while(accumulator > FIXED_DELTA_TIME){
            FixedUpdate(dt);
            accumulator -= FIXED_DELTA_TIME;
        }
        Update(dt);

        Draw();
    }

    CloseWindow();
    return 0;
}

void Update(float dt)
{
}

void FixedUpdate(float dt)
{
}

void Draw()
{
    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawFPS(0, 0);

    EndDrawing();
}