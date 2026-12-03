#pragma once

#include <cstdint>

namespace Engine::Core {

    using SceneType = std::uint32_t;

    enum class Operation : std::uint8_t {
        NONE,
        PUSH,
        POP,
        REPLACE,
        EXIT
    };

    struct SceneRequest {
        SceneType m_sceneType;
        Operation m_operation = Operation::NONE;
    };

}
