#include "GlobalDef.h"
#include "Player.h"
#include <algorithm>
#include "reasings.h"
#include "raymath.h"
#include "Input.h"
#include "ActionData.h"

Player::Player()
{
    TraceLog(LOG_INFO, "player spawn!!");
    m_stateTimerMap[PlayerState::FREE] = 0;
    m_stateTimerMap[PlayerState::JUMP] = 0;
    m_stateTimerMap[PlayerState::ACTION] = 0;
    m_pos = Vector2{100, SCREEN_HEIGHT / 2};
}

void Player::FixedUpdate(const Input &input, float f_dt)
{
    Vector2 dir = input.GetMove();
    dir.y *= Y_SPEED; // 画面の深いところに移動するスピードは2/3
    ChangePos(dir * SPEED * f_dt);

    if (IsState(PlayerState::FREE) && input.WasPressed(Action::Jump))
    {
        EnterJump();
    }
    if (IsState(PlayerState::JUMP))
    {
        OnJump();
    }

    if (input.WasPressed(Action::Attack))
    {
        if (IsState(PlayerState::FREE))
        {
            EnterAction(m_startActionId);
        }
        else if (IsState(PlayerState::ACTION))
        {
            const auto *next = CheckNextAction(m_curActionId, m_stateTimerMap[PlayerState::ACTION], Action::Attack);
            if (next != nullptr)
            {
                EnterAction(next->nextId);
            }
        }
    }
    if (IsState(PlayerState::ACTION))
    {
        OnAction();
    }

    Physics();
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

    DrawText(TextFormat("State: %d", static_cast<int>(m_state)), 10, 30, 20, BLACK);
    if (IsState(PlayerState::ACTION))
    {
    }
}

void Player::ChangePos(const Vector2 &dir)
{
    m_pos += dir;
}

const CancelSeg *Player::CheckNextAction(int actionId, int curFrame, Action action) const
{
    const auto &actionData = ActionDataManager::GetActionData(actionId);
    for (auto &next : actionData.nexts)
    {
        if (next.cancelAction == action && curFrame >= next.from && curFrame <= next.to)
        {
            return &next;
        }
    }
    return nullptr;
}

void Player::EnterAction(int actionId)
{
    m_curActionId = actionId;
    SetState(PlayerState::ACTION);
}

void Player::OnAction()
{
    m_stateTimerMap[PlayerState::ACTION]++;
    const auto &actionData = ActionDataManager::GetActionData(m_curActionId);
    const int curFrame = m_stateTimerMap[PlayerState::ACTION];
    for (int i = 0; i < actionData.frames.size(); ++i)
    {
        const auto &data = actionData.frames[i];
        if (curFrame > data.to)
            continue;
        if (curFrame >= data.from && curFrame <= data.to)
        {
            ChangePos(data.dir);
            break;
        }
    }
    // TODO: 动作结束check
}

void Player::ExitAciton()
{
    SetState(PlayerState::FREE);
}

void Player::EnterJump()
{
    m_height = 0;
    SetState(PlayerState::JUMP);
}

void Player::OnJump()
{
    m_stateTimerMap[PlayerState::JUMP]++;
    const int stateTimer = m_stateTimerMap[PlayerState::JUMP];
    if (stateTimer > JUMP_DURATION * 2)
    {
        ExitJump();
        return;
    }
    const float t = static_cast<float>(stateTimer);
    const float duration = static_cast<float>(JUMP_DURATION);
    if (stateTimer <= JUMP_DURATION)
    {
        m_height = EaseQuadOut(t, 0, JUMP_HEIGHT, duration);
    }
    else
    {
        m_height = EaseQuadIn(t - duration, JUMP_HEIGHT, -JUMP_HEIGHT, duration);
    }
}

void Player::ExitJump()
{
    SetState(PlayerState::FREE);
}
