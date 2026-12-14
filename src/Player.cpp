#include "GlobalDef.h"
#include "Player.h"
#include <algorithm>
#include "reasings.h"
#include "raymath.h"
#include "Input.h"
#include "ActionData.h"
#include <string>

Player::Player()
{
    TraceLog(LOG_INFO, "player spawn!!");
    m_stateTimerMap[PlayerState::FREE] = DEFAULT_START_FRAME;
    m_stateTimerMap[PlayerState::JUMP] = DEFAULT_START_FRAME;
    m_stateTimerMap[PlayerState::ACTION] = DEFAULT_START_FRAME;
    m_pos = Vector2{100, SCREEN_HEIGHT / 2};
}

void Player::FixedUpdate(const Input &input, float f_dt)
{
    Transition(input);

    switch (m_state)
    {
    case PlayerState::FREE:
        OnMove(input.GetMove(), f_dt);
        break;
    case PlayerState::JUMP:
        OnMove(input.GetMove(), f_dt);
        OnJump();
        break;
    case PlayerState::ACTION:
        OnAction();
        break;
    default:
        break;
    }

    Physics();
}

void Player::LateFixedUpdate(float f_dt)
{
    m_stateTimerMap[m_state]++;
    int nextFrame = m_stateTimerMap[m_state];
    switch (m_state)
    {
    case PlayerState::JUMP:
        if (nextFrame > JUMP_DURATION * 2)
        {
            ExitJump();
        }
        break;
    case PlayerState::ACTION:
    {
        const auto &data = ActionDataManager::GetActionData(m_curActionId);
        if (nextFrame > data.frames.back().to)
        {
            ExitAciton();
        }
        break;
    }
    default:
        break;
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
    m_stateTimerMap[m_state] = DEFAULT_START_FRAME;
}

void Player::Renderer() const
{
    DrawEllipseV(m_pos, 40.0f, 12.0f, Fade(BLACK, 0.3f));
    DrawRectangleV({m_pos.x - BODY_WIDTH / 2, m_pos.y - BODY_HEIGHT - m_height}, {BODY_WIDTH, BODY_HEIGHT}, BLUE);

    #ifdef GAME_DEBUG
    DrawText(TextFormat("State: %d", static_cast<int>(m_state)), 0, 30, 20, BLACK);
    if (IsState(PlayerState::ACTION))
    {
        const ActionData &data = ActionDataManager::GetActionData(m_curActionId);
        int curFrame = m_stateTimerMap.at(m_state);
        DrawText(TextFormat("ActionName: %s", data.name.c_str()), 0, 50, 20, BLACK);
        for (auto &&seg : data.frames)
        {
            if (curFrame >= seg.from && curFrame <= seg.to && seg.hitbox.has_value())
            {
                Rectangle hitboxRect = seg.hitbox.value().rect;
                hitboxRect.x += m_pos.x;
                hitboxRect.y = m_pos.y - hitboxRect.y;
                DrawRectangleRec(hitboxRect, RED);

                break;
            }
        }
    }
    #endif
}

void Player::Transition(const Input &input)
{
    switch (m_state)
    {
    case PlayerState::FREE:
        if (input.WasPressed(Action::Jump))
        {
            EnterJump();
        }
        else if (input.WasPressed(Action::Attack))
        {
            EnterAction(m_startActionId);
        }

        break;
    case PlayerState::JUMP:
        break;
    case PlayerState::ACTION:
        if (input.WasPressed(Action::Attack))
        {
            const auto *next = CheckNextAction(m_curActionId, m_stateTimerMap[PlayerState::ACTION], Action::Attack);
            if (next != nullptr)
            {
                EnterAction(next->nextId);
            }
        }
        break;
    default:
        break;
    }
}

void Player::ChangePos(const Vector2 &dir)
{
    m_pos += dir;
}

void Player::OnMove(Vector2 dir, float f_dt)
{
    dir.y *= Y_SPEED; // 画面の深いところに移動するスピードは2/3
    ChangePos(dir * SPEED * f_dt);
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
    const auto &actionData = ActionDataManager::GetActionData(m_curActionId);
    const int curFrame = m_stateTimerMap[PlayerState::ACTION];

    for (int i = 0; i < actionData.frames.size(); ++i)
    {
        const auto &data = actionData.frames[i];
        if (curFrame > data.to)
            continue;

        ChangePos(data.dir);
        break;
    }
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
    const int stateTimer = m_stateTimerMap[PlayerState::JUMP];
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
