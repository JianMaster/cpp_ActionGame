#include "ActionData.h"

const std::unordered_map<int, ActionData> ActionDataManager::m_datas{
    {0, ActionData{
            .id = 0,
            .name = "Attack0",
            .frames = {
                {1, 4, {0, 0}, std::nullopt},
                {5, 8, {0, 0}, HitBox{0, {40, 100, 50, 50}, 100, 10}},
                {9, 16, {0, 0}, std::nullopt},
            },
            .nexts = {
                {1, Action::Attack, 10, 16},
            },
        }},
    {1, ActionData{
            .id = 1,
            .name = "Attack1",
            .frames = {
                {1, 8, {0, 0}, std::nullopt},
                {9, 12, {0, 0}, HitBox{0, {40, 100, 50, 50}, 200, 15}},
                {13, 22, {0, 0}, std::nullopt},
            },
            .nexts = {
                {2, Action::Attack, 13, 22},
            },
        }},
    {2, ActionData{
            .id = 2,
            .name = "Attack2",
            .frames = {
                {1, 10, {0, 0}, std::nullopt},
                {11, 13, {0, 0}, HitBox{0, {40, 100, 50, 50}, 300, 10}},
                {14, 25, {0, 0}, std::nullopt},
            },
            .nexts = {},
        }},
};

const ActionData &ActionDataManager::GetActionData(int id)
{
    return m_datas.at(id);
}
