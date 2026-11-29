#pragma once

#include "raylib.h"
#include "Input.h"
#include "GlobalDef.h"


class Player
{
private:
    Vector2 m_pos{0, 0};
    float m_height{0};
    bool m_isJump{false};

public:
    Player(/* args */);
    void FixedUpdate(const Input &, float);
    void Renderer();
};
