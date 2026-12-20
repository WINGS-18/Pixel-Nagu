#include "snake/entities/Snake.h"
#include "engine/math/vector2C.h"
#include "engine/systems/input/inputQueue.h"
#include "snake/GameConfig.h"

namespace sg {

    static constexpr std::size_t MIN_SELF_COLLISION_LENGTH = 5;

    namespace en = Engine;    

    Snake::Snake(std::size_t capacity)
        : m_segments(capacity), m_snakeEvents(2,
                {
                    {'W', {static_cast<std::uint32_t>(Direction::UP)}},
                    {'A', {static_cast<std::uint32_t>(Direction::LEFT)}},
                    {'S', {static_cast<std::uint32_t>(Direction::DOWN)}},
                    {'D', {static_cast<std::uint32_t>(Direction::RIGHT)}}
                },
                0
            )
    {

    }

    void Snake::incrementScore() noexcept {
        ++m_score;
    }

    int Snake::getScore() const noexcept {
        return m_score;
    }

    void Snake::setup() {
        m_currDirection = Direction::RIGHT;
        m_segments.push({START_POS_SNAKE_X, START_POS_SNAKE_Y});
    }

    const ctl::ring_buffer<Engine::Math::vector2f>& Snake::getSegments() const noexcept {
        return m_segments;
    }

    const Engine::Math::vector2f& Snake::head() const noexcept {
        return m_segments.back();
    }

    char Snake::sprite() const noexcept {
        return m_sprite;
    }

    void Snake::setDirection(Engine::Input::ActionId action) {

        if(static_cast<Direction>(action) == Direction::NONE) {
            return;
        }
        
        if(!opposite(static_cast<Direction>(action))) {
            m_currDirection = static_cast<Direction>(action);
        }
    }

    bool Snake::opposite(Direction direction) {
        if(direction == Direction::RIGHT && m_currDirection == Direction::LEFT) return true;
        if(direction == Direction::LEFT && m_currDirection == Direction::RIGHT) return true;
        if(direction == Direction::UP && m_currDirection == Direction::DOWN) return true;
        if(direction == Direction::DOWN && m_currDirection == Direction::UP) return true;
        return false;
    }

    bool Snake::didSelfCollide() {
        if(m_segments.size() < MIN_SELF_COLLISION_LENGTH) {
            return false;
        }

        // i < body.size() - 1 can give critical bug if body.size reaches unit64 limit.
        // i + 1 < body.size() works same.
        for(std::size_t i = 0; i + 1 < m_segments.size(); i++) {
            if(m_segments[i] == m_segments.back()) {
                return true;
            }
        }

        return false;
    }

    void Snake::moveSnake(Engine::Math::vector2f directionVector) noexcept {
        auto newHead = m_segments.back() + directionVector;
        
        if(!m_didGrow) {
            m_segments.pop();
        }else {
            m_didGrow = false;
        }

        m_segments.push(newHead);
    }

    void Snake::move() noexcept {
        moveSnake(directionVectorMap.at(m_currDirection));
    }


    void Snake::clear() noexcept {
        m_segments.clear();
    }

    void Snake::snakeAteFood() {
        m_didGrow = true;
    }

    ///////////////////////////////////////////////////////////////
    ////////////// FOOD IMPLEMENTATION ////////////////////////////
    ///////////////////////////////////////////////////////////////

    Food::Food(std::initializer_list<std::initializer_list<char>> sprite)
        : m_food(sprite) {}

    bool Food::wasEaten(Engine::Math::Rect<float> transform) noexcept {
        if(getGlobalBounds().intersect(transform)) {
            return true;
        }
        return false;
    }

    en::Math::Rect<float> Food::getGlobalBounds() const noexcept{
        return m_food.getGlobalBounds();
    }

    void Food::setPosition(float x, float y) {
        if(m_food.m_active) {
            m_food.setPosition(x, y);
            m_food.m_active = true;
        }
    }

    const Engine::Render::SpriteGrid& Food::getSpriteGrid() const noexcept {
        return m_food;
    }

}
