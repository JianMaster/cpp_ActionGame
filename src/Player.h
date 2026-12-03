#pragma once

#include "raylib.h"
#include <unordered_map>

class Input;
enum class PlayerState
{
    FREE,
    JUMP,
    ACTION
};

class Player
{
private:
    Vector2 m_pos{0, 0};
    PlayerState m_state{PlayerState::FREE};
    std::unordered_map<PlayerState, int> m_stateTimerMap{
        {PlayerState::FREE, 0},
        {PlayerState::JUMP, 0},
        {PlayerState::ACTION, 0},
    };

    // Jump
    float m_height{0};
    int m_jumpDir{0};

    void OnJump();
    void Physics();
    void SetState(PlayerState newState);

public:
    Player(/* args */);
    void FixedUpdate(const Input &, float f_dt);
    void Renderer() const;
    inline bool IsState(PlayerState state) const { return m_state == state; }
    inline PlayerState GetState() const { return m_state; }
};
