#pragma once

#include "raylib.h"
#include "Input.h"
#include <optional>
#include <vector>
#include <unordered_map>
#include <string>

struct HitBox
{
    int id;
    Rectangle rect;
    int damage;
    int hitStun;
};

struct ActionSeg
{
    int from;
    int to;
    Vector2 dir;
    std::optional<HitBox> hitbox;
};

struct CancelSeg{
    int nextId;
    Action cancelAction;
    int from;
    int to;
};

struct ActionData
{
    int id;
    std::string name;
    std::vector<ActionSeg> frames;
    std::vector<CancelSeg> nexts;
};

class ActionDataManager
{
private:
    static const std::unordered_map<int, ActionData> m_datas;

public:
    static const ActionData& GetActionData(int id);
};
