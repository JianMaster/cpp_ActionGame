#pragma once

#include "raylib.h"
#include "Input.h"
#include "GlobalDef.h"
#include <algorithm>
#include "reasings.h"


class Player
{
private:
    Vector2 m_pos{0, 0};
    
    // Jump
    float m_height{0};
    bool m_isJump{false};
    int m_jumpDir{0};
    float m_jumpTimer{0};

    void OnJump(float);
    void Physics();

public:
    Player(/* args */);
    void FixedUpdate(const Input &, float);
    void Renderer();
};
