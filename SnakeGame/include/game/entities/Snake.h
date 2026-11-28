#pragma once

#include "ctl/ring_buffer.hpp"
#include "ctl/static_flat_map.hpp"
#include "engine/math/vector2C.h"
#include "engine/render/SpriteGrid.h"
#include "engine/systems/input/inputQueue.h"

namespace sg {

    enum class Direction : std::uint8_t {
        NONE,
        RIGHT,
        LEFT,
        UP,
        DOWN
    };

    inline const ctl::static_flat_map<Direction, Engine::Math::vector2f, 6> directionVectorMap = {
        {Direction::NONE, Engine::Math::vector2f{0, 0}},
        {Direction::RIGHT, Engine::Math::vector2f{1, 0}},
        {Direction::LEFT, Engine::Math::vector2f{-1, 0}},
        {Direction::UP, Engine::Math::vector2f{0, -1}},
        {Direction::DOWN, Engine::Math::vector2f{0, 1}}
    };

    class Snake {
    private:
        ctl::ring_buffer<Engine::Math::vector2f> m_segments;
        int m_score = 0;
        Direction m_currDirection = Direction::RIGHT;
        char m_sprite {'O'};
        bool m_didGrow = false;

    public:
        Engine::Input::i_Queue m_snakeEvents;

    public:
        Snake(std::size_t capacity);

        void incrementScore() noexcept;
        int getScore() const noexcept;
        void resetScore() noexcept {m_score = 0;}

        void setDirection(Engine::Input::ActionId action);
        bool opposite(Direction direction);
        void setup();

        void moveSnake(Engine::Math::vector2f directionVector) noexcept;
        void move() noexcept;
        void clear() noexcept;

        const ctl::ring_buffer<Engine::Math::vector2f>& getSegments() const noexcept;
        const Engine::Math::vector2f& head() const noexcept;
        char sprite() const noexcept;

        bool didSelfCollide();
        void snakeAteFood();

    };



    class Food {
    private:
        Engine::Render::SpriteGrid m_food;

    public:
        Food(std::initializer_list<std::initializer_list<char>> sprite);

        bool wasEaten(Engine::Math::Rect<float> transform) noexcept;
        Engine::Math::Rect<float> getGlobalBounds() const noexcept;
        void setPosition(float x, float ys);

        const Engine::Render::SpriteGrid& getSpriteGrid() const noexcept;
    };

}
