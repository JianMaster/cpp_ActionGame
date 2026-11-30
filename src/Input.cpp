#include "Input.h"
#include "raymath.h"

Input::Input()
{
    m_keyMap[Action::Jump] = false;
    m_keyMap[Action::Attack] = false;
    m_keyMap[Action::Pause] = false;
}

void Input::Update(float dt)
{
    m_dir = Vector2Zero();
    if (IsKeyDown(KEY_W))
        m_dir.y -= 1;
    if (IsKeyDown(KEY_S))
        m_dir.y += 1;
    if (IsKeyDown(KEY_A))
        m_dir.x -= 1;
    if (IsKeyDown(KEY_D))
        m_dir.x += 1;
    m_dir = Vector2Normalize(m_dir);

    if (IsKeyPressed(KEY_K))
        m_keyMap[Action::Jump] = true;
    if (IsKeyPressed(KEY_J))
        m_keyMap[Action::Attack] = true;
    if (IsKeyPressed(KEY_P))
        m_keyMap[Action::Pause] = true;
}

void Input::Reset()
{
    for (auto &[action, down] : m_keyMap)
    {
        down = false;
    }
}

Vector2 Input::GetMove() const
{
    return m_dir;
}

bool Input::WasPressed(Action a) const
{
    auto it = m_keyMap.find(a);
    return it != m_keyMap.end() && it->second;
}

bool Input::IsDown(Action a) const
{
    if (a == Action::Jump)
    {
        return IsKeyDown(KEY_K);
    }
    if (a == Action::Attack)
    {
        return IsKeyDown(KEY_J);
    }

    return false;
}
