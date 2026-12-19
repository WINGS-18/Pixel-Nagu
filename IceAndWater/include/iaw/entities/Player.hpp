#pragma once

#include "PlayerUtilities.hpp"
#include "iaw/entities/PlayerUtilities.hpp"

#include "engine/math/vector2C.h"
#include "engine/systems/input/inputQueue.h"
#include "engine/render/SpriteGrid.h"
#include <cstddef>
#include <initializer_list>

namespace iw {

    class Player {
    private:
        Engine::Render::SpriteGrid m_sprite;
        Engine::Math::vector2f m_velocity {0.0f, 0.0f};
        PlayerMovementValues m_pmValues {25.0f, 2.5f};

        Roles m_role;
        States m_state;

    public:
        Engine::Input::i_Queue m_playerEvents;

    public:
        Player(std::initializer_list<std::initializer_list<char>> cells, Roles role, States state);
        Player(std::size_t height, std::size_t width, char cell, Roles role, States state);
        
        void updateVelocity(float dt);
        void move(float dt);

        const Engine::Render::SpriteGrid& getBody() const noexcept;
    };
}