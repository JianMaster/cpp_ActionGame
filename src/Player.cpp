#include "Player.h"

Player::Player()
{
    TraceLog(LOG_INFO, "player spawn!!");
    m_pos = Vector2{100, SCREEN_HEIGHT / 2};
}

void Player::FixedUpdate(const Input &input, float f_dt)
{
    if (!m_isJump && input.WasPressed(Action::Jump))
    {
        m_isJump = true;
    }

    Vector2 dir = input.GetMove();
    dir.y *= 0.66f; // 画面の深いところに移動するスピードは2/3
    m_pos += dir * SPEED * f_dt;
}

void Player::Renderer()
{
    DrawRectangle((int)m_pos.x, (int)m_pos.y, BODY_WIDTH, BODY_HEIGHT, RED);
}
