#pragma once

#include <unordered_map>
#include "raylib.h"
#include "raymath.h"

enum class Action
{
    Jump,
    Attack,
    Pause,
};

class Input
{
private:
    Vector2 m_dir{0, 0};
    std::unordered_map<Action, bool> m_keyMap{};

public:
    Input();
    void Update(float);
    void Reset();
    Vector2 GetMove() const;
    bool WasPressed(Action) const;
    bool IsDown(Action) const;
};