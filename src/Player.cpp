#include "GlobalDef.h"
#include "Player.h"
#include <algorithm>
#include "reasings.h"
#include "raymath.h"
#include "Input.h"

Player::Player()
{
    TraceLog(LOG_INFO, "player spawn!!");
    m_pos = Vector2{100, SCREEN_HEIGHT / 2};
}

void Player::FixedUpdate(const Input &input, float f_dt)
{
    Vector2 dir = input.GetMove();
    dir.y *= Y_SPEED; // 画面の深いところに移動するスピードは2/3
    m_pos += dir * SPEED * f_dt;
    Physics();

    if (!m_isJump && input.WasPressed(Action::Jump))
    {
        m_isJump = true;
        m_height = 0;
        m_jumpTimer = 0;
    }
    if (m_isJump)
    {
        OnJump(f_dt);
    }
}

void Player::Physics()
{
    float y = Clamp(m_pos.y, 0 + BACKGROUND_HEIGHT, SCREEN_HEIGHT);
    m_pos.y = y;
}

void Player::Renderer() const
{
    DrawEllipseV(m_pos, 40.0f, 12.0f, Fade(BLACK, 0.3f));
    DrawRectangleV({m_pos.x - BODY_WIDTH / 2, m_pos.y - BODY_HEIGHT - m_height}, {BODY_WIDTH, BODY_HEIGHT}, RED);
}

void Player::OnJump(float f_dt)
{
    m_jumpTimer += f_dt;
    if (m_jumpTimer < JUMP_DURATION)
    {
        m_height = EaseQuadOut(m_jumpTimer, 0, JUMP_HEIGHT, JUMP_DURATION);
    }
    else
    {
        m_jumpTimer = std::min(m_jumpTimer, JUMP_DURATION * 2);
        m_height = EaseQuadIn(m_jumpTimer - JUMP_DURATION, JUMP_HEIGHT, -JUMP_HEIGHT, JUMP_DURATION);
    }
    if (m_jumpTimer >= JUMP_DURATION * 2)
    {
        m_isJump = false;
    }
}
