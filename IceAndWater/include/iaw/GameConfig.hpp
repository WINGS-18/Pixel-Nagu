#pragma once

#include "ctl/enum_table.hpp"
#include "ctl/static_flat_map.hpp"
#include "entities/PlayerUtilities.hpp"
#include "iaw/entities/PlayerUtilities.hpp"

#include <cstdint>

namespace iw {

    enum class SceneEnum : std::uint8_t {
        NONE = 0,
        MENU,
        GAMEPLAY,
        GAME_OVER,
        EXIT
    };

    inline const ctl::enum_table<float, Direction, 5> ANGLE_TABLE =
    {
        //          IDLE          UP        DOWN         RIGHT      LEFT
        {
            { -1.0f,  90.0f, 270.0f,   0.0f, 180.0f }, // IDLE
            { 90.0f,  90.0f,  -1.0f,  45.0f, 135.0f }, // UP
            {270.0f,  -1.0f, 270.0f, 315.0f, 225.0f }, // DOWN
            {  0.0f,  45.0f, 315.0f,   0.0f,  -1.0f }, // RIGHT
            {180.0f, 135.0f, 225.0f,  -1.0f, 180.0f }  // LEFT
        }
    };

    inline const ctl::static_flat_map<Action, Direction, 4> ACTION_DIRECTION_MAP =
    {
        {Action::NONE, Direction::IDLE},
        {Action::MOVE_RIGHT, Direction::RIGHT},
        {Action::MOVE_LEFT, Direction::LEFT},
        {Action::JUMP, Direction::UP},
    };

}