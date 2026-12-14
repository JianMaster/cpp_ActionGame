#pragma once

#include "raylib.h"
#include <unordered_map>

class Input;
struct CancelSeg;
enum class Action;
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
    std::unordered_map<PlayerState, int> m_stateTimerMap;

    // Jump
    float m_height{0};
    int m_jumpDir{0};

    // Action
    int m_startActionId{0};
    int m_curActionId{0};

    void Transition(const Input &input);

    void ChangePos(const Vector2 &dir);
    void OnMove(Vector2 dir, float f_dt);

    const CancelSeg *CheckNextAction(int actionId, int curFrame, Action action) const;
    void EnterAction(int actionId);
    void OnAction();
    void ExitAciton();

    void EnterJump();
    void OnJump();
    void ExitJump();
    
    void Physics();
    void SetState(PlayerState newState);

public:
    Player(/* args */);
    void FixedUpdate(const Input &, float f_dt);
    void LateFixedUpdate(float f_dt);
    void Renderer() const;
    inline bool IsState(PlayerState state) const { return m_state == state; }
    inline PlayerState GetState() const { return m_state; }
};
