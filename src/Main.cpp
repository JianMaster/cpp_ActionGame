#include "raylib.h"
#include <algorithm>
#include <string>
#include "Input.h"
using std::string;

constexpr int SCREEN_WIDTH = 1280;
constexpr int SCREEN_HEIGHT = 720;
constexpr float FIXED_DELTA_TIME = 0.02f;
constexpr float FIXED_ACCUMULATOR_LIMIT = 0.25f;

void Update(float dt);
void FixedUpdate(float dt);
void Draw();

Input input{};
int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "ActionGame");
    SetTargetFPS(60);

    float accumulator = 0; // fixedTime

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        input.Update(dt);
        accumulator = std::min(accumulator + dt, FIXED_ACCUMULATOR_LIMIT);
        while (accumulator >= FIXED_DELTA_TIME)
        {
            FixedUpdate(FIXED_DELTA_TIME);
            accumulator -= FIXED_DELTA_TIME;
            input.Reset();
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

bool sch = false;
void FixedUpdate(float fixedDt)
{
    if (input.WasPressed(Action::Attack))
    {

        if (sch)
        {
            SetTargetFPS(15);
        }
        else
        {
            SetTargetFPS(144);
        }
        sch = !sch;
    }
    auto dir = input.GetMove();
    if (dir != Vector2Zero())
    {
        TraceLog(LOG_INFO, "dir = (%.2f, %.2f)", dir.x, dir.y);
    }
    if (input.WasPressed(Action::Jump))
        TraceLog(LOG_INFO, "Jump pressed");
}

void Draw()
{
    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawFPS(0, 0);

    EndDrawing();
}