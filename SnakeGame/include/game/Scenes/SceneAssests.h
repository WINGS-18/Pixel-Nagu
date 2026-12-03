#pragma once

#include <cstdint>

namespace sg {

    enum class SceneEnum : std::uint8_t {
        None = 0,
        MenuScene,
        GameplayScene,
        GameOver,
        EXIT
    };

    enum class Action : std::uint8_t {
        NONE,
        EXIT
    };

}