#include "raylib.h"
#include "Input.h"
#include <optional>
#include <vector>

struct HitBox
{
    int id;
    Rectangle rect;
    int damage;
    int hitStun;
    int height;
};

struct ActionFrame
{
    Vector2 dir;
    std::optional<HitBox> hitbox;
};

struct ActionData
{
    std::vector<ActionFrame> frames;
    std::vector<ActionData*> nexts;
    int from;
    int to;
    Action cancelAction;
};

