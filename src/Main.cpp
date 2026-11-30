#include "GlobalDef.h"
#include "raylib.h"
#include "raymath.h"
#include <algorithm>
#include <string>
#include "Input.h"
#include "Player.h"
using std::string;

struct Main
{
    Input m_input{};
    Player m_player{};
    void Entry();
    void Update(float dt);
    void FixedUpdate(float dt);
    void Draw();
};

int main()
{
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "ActionGame");
    SetTargetFPS(60);
    Main game{};
    game.Entry();
    CloseWindow();
    return 0;
}

void Main::Entry()
{
    float accumulator = 0; // fixedTime

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        m_input.Update(dt);
        accumulator = std::min(accumulator + dt, FIXED_ACCUMULATOR_LIMIT);
        while (accumulator >= FIXED_DELTA_TIME)
        {
            FixedUpdate(FIXED_DELTA_TIME);
            accumulator -= FIXED_DELTA_TIME;
            m_input.Reset();
        }
        Update(dt);

        Draw();
    }
}

void Main::Update(float dt)
{
}

bool sch = false;
void Main::FixedUpdate(float fixedDt)
{
    m_player.FixedUpdate(m_input, fixedDt);
    if (m_input.WasPressed(Action::Pause))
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
    auto dir = m_input.GetMove();
    if (dir != Vector2Zero())
    {
        TraceLog(LOG_INFO, "dir = (%.2f, %.2f)", dir.x, dir.y);
    }
    if (m_input.WasPressed(Action::Jump))
        TraceLog(LOG_INFO, "Jump pressed");
}

void Main::Draw()
{
    BeginDrawing();
    ClearBackground(RAYWHITE);

    DrawFPS(0, 0);
    m_player.Renderer();

    EndDrawing();
}
