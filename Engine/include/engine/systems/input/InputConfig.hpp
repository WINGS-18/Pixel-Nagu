#pragma once

#include <cstdint>

namespace Engine::Input {

    static constexpr std::size_t MAX_KEYS_SIZE = 20;

    using ActionId = std::uint32_t;

    struct KeyAction {
        ActionId id;
        bool isHeldMode = false;
    };

}