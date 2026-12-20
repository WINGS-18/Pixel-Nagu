#pragma once

#include "ctl/static_flat_map.hpp"
#include "engine/systems/input/inputQueue.h"
#include <cstddef>
#include <cstdint>

namespace sg {

    inline constexpr std::size_t GRID_ROWS = 30;
    inline constexpr std::size_t GRID_COLS = 50;

    inline constexpr int PLAY_MIN_X = 1;
    inline constexpr int PLAY_MAX_X = static_cast<int>(GRID_COLS) - 1;
    inline constexpr int PLAY_MIN_Y = 1;
    inline constexpr int PLAY_MAX_Y = static_cast<int>(GRID_ROWS) - 1;

    inline constexpr std::size_t MAX_SNAKE_CAPACITY = (GRID_ROWS - 2) * (GRID_COLS - 2);

    inline constexpr float START_POS_FOOD_X = 37.0f;
    inline constexpr float START_POS_FOOD_Y = 17.0f;
    
    inline constexpr float START_POS_SNAKE_X = 2.0f;
    inline constexpr float START_POS_SNAKE_Y = 1.0f;
    
    enum class SceneEnum : std::uint8_t {
        NONE = 0,
        MENU,
        GAMEPLAY,
        GAME_OVER,
        EXIT
    };

    enum class Action : std::uint8_t {
        NONE = 0,
        CONFIRM,
        BACK,
        EXIT
    };


    inline const ctl::static_flat_map<int, Engine::Input::KeyAction, 20> SYSTEM_BINDINGS = {
        {' ', {static_cast<Engine::Input::ActionId>(Action::CONFIRM)}},
        {'M', {static_cast<Engine::Input::ActionId>(Action::BACK)}},
        {'Q', {static_cast<Engine::Input::ActionId>(Action::EXIT)}}
    };

    inline constexpr Engine::Input::ActionId NULL_SYSTEM_BINDING = static_cast<Engine::Input::ActionId>(Action::NONE);
}