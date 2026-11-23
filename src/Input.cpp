#include "Input.h"

Input::Input()
{
    _keyMap[Action::Jump] = false;
    _keyMap[Action::Attack] = false;
}

void Input::Update(float dt)
{
    _dir = Vector2Zero();
    if (IsKeyDown(KEY_W))
        _dir.y -= 1;
    if (IsKeyDown(KEY_S))
        _dir.y += 1;
    if (IsKeyDown(KEY_A))
        _dir.x -= 1;
    if (IsKeyDown(KEY_D))
        _dir.x += 1;
    _dir = Vector2Normalize(_dir);

    if (IsKeyPressed(KEY_K))
        _keyMap[Action::Jump] = true;
    if (IsKeyPressed(KEY_J))
        _keyMap[Action::Attack] = true;
}

void Input::Reset()
{
    _dir = Vector2Zero();
    for (auto &[action, down] : _keyMap)
    {
        down = false;
    }
}

Vector2 Input::GetMove() const
{
    return _dir;
}

bool Input::WasPressed(Action a) const
{
    auto it = _keyMap.find(a);
    return it->second;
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
