#include "iaw/entities/Player.hpp"
#include "engine/systems/input/inputQueue.h"
#include "engine/render/SpriteGrid.h"

#include <initializer_list>
#include <iostream>

namespace iw {

    Player::Player(std::initializer_list<std::initializer_list<char>> cells, Roles role, States state)
        : m_sprite(cells), m_role(role), m_state(state),
         m_playerEvents(5,
            {
                        {'W', {static_cast<std::uint32_t>(Action::JUMP)}},
                        {'A', {static_cast<std::uint32_t>(Action::MOVE_LEFT)}},
                        {'D', {static_cast<std::uint32_t>(Action::MOVE_RIGHT)}}
            },
            static_cast<std::uint32_t>(Action::NONE)
        ){
            m_sprite.setPosition(3, 28);
        }

    Player::Player(std::size_t height, std::size_t width, char cell, Roles role, States state)
        : m_sprite(height, width, cell), m_role(role), m_state(state), 
            m_playerEvents(5,
            {
                        {'W', {static_cast<std::uint32_t>(Action::JUMP)}},
                        {'A', {static_cast<std::uint32_t>(Action::MOVE_LEFT)}},
                        {'D', {static_cast<std::uint32_t>(Action::MOVE_RIGHT)}}
            },
            static_cast<std::uint32_t>(Action::NONE)
        )
    {
        m_sprite.setPosition(3, 28);
    }

    void Player::updateVelocity(float dt) {
        // if(m_direction == Engine::Direction::Idle)  return;
        static int count = 0;
        
        if(count == 0)  {m_velocity.y = -m_pmValues.jump;}
        float g = 0.5f;
        m_velocity.y += g;
        std::cout << m_velocity.x << std::endl;
        std::cout << m_velocity.y;
        count++;
    }

    void Player::move(float dt) {
        m_sprite.move(m_velocity * dt);
    }

    const Engine::Render::SpriteGrid& Player::getBody() const noexcept {
        return m_sprite;
    }

}