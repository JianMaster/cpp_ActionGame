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

    if (IsState(PlayerState::FREE) && input.WasPressed(Action::Jump))
    {
        m_height = 0;
        SetState(PlayerState::JUMP);
    }
    if (IsState(PlayerState::JUMP))
    {
        OnJump();
    }
}

void Player::Physics()
{
    float y = Clamp(m_pos.y, 0 + BACKGROUND_HEIGHT, SCREEN_HEIGHT);
    m_pos.y = y;
}

void Player::SetState(PlayerState newState)
{
    m_state = newState;
    m_stateTimerMap[m_state] = 0;
}

void Player::Renderer() const
{
    DrawEllipseV(m_pos, 40.0f, 12.0f, Fade(BLACK, 0.3f));
    DrawRectangleV({m_pos.x - BODY_WIDTH / 2, m_pos.y - BODY_HEIGHT - m_height}, {BODY_WIDTH, BODY_HEIGHT}, RED);
}

void Player::OnJump()
{
    const int stateTimer = m_stateTimerMap[PlayerState::JUMP];
    const float t = static_cast<float>(stateTimer);
    const float duration = static_cast<float>(JUMP_DURATION);
    if (stateTimer < JUMP_DURATION)
    {
        m_height = EaseQuadOut(t, 0, JUMP_HEIGHT, duration);
    }
    else
    {
        m_height = EaseQuadIn(t - duration, JUMP_HEIGHT, -JUMP_HEIGHT, duration);
    }
    if (stateTimer >= JUMP_DURATION * 2)
    {
        SetState(PlayerState::FREE);
    }
    m_stateTimerMap[PlayerState::JUMP]++;
}
