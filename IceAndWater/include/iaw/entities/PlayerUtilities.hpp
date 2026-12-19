#pragma once

namespace iw {

    enum class States {
        NONE = 0,
        ICE,
        Water,
    };

    enum class Roles {
        NONE = 0,
        ICYBOY,
        WATTAGURL
    };

    enum class Direction {
        IDLE = 0,
        UP,
        DOWN,
        RIGHT,
        LEFT,
    };

    enum class Action {
        NONE = 0,
        JUMP,
        MOVE_RIGHT,
        MOVE_LEFT
    };

    struct PlayerMovementValues {
        float jump {0.0f};
        float walk {0.0f};
    };

}