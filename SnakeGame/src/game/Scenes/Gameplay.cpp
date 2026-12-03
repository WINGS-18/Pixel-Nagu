#include "game/Scenes/Gameplay.h"
#include "engine/core/SceneRequest.h"
#include "engine/systems/input/inputQueue.h"
#include "engine/assets/Utilities.h"
#include "engine/core/SceneManager.h"
#include "game/Scenes/SceneAssests.h"
#include <format>

namespace sg {

    GameplayScene::GameplayScene() :
        m_snake(100), m_food({{'a'}}) {

        m_walls = {sg::Wall{30, 1, '#'}, sg::Wall{1, 50, '#'}, sg::Wall{30, 1, '#'}, sg::Wall{1, 50, '#'}};
    }

    void GameplayScene::onInit() {

        m_food.setPosition(37, 17);

        m_walls[0].setPosition(0, 0);
        m_walls[1].setPosition(0, 0);
        m_walls[2].setPosition(49, 0);
        m_walls[3].setPosition(0, 29);

        m_snake.clear();
        m_snake.setup();
    }

    Engine::Core::SceneRequest GameplayScene::onUpdate(Engine::Input::i_Queue& events, float dt) {
        Engine::Math::Rect<float> snakeHead;
        m_snake.m_snakeEvents.registerPress();
        events.registerPress();
        while(!m_snake.m_snakeEvents.empty()) {
            auto keyPress = m_snake.m_snakeEvents.getPressedKeyForPollKey();
            m_snake.setDirection(keyPress);
        }
        m_snake.move();
        snakeHead.m_min = m_snake.head();
        snakeHead.m_max = m_snake.head();
        if(m_food.wasEaten(snakeHead)) {
            m_snake.snakeAteFood();
            m_snake.incrementScore();
            m_food.setPosition(Engine::Utility::randomInt(10, 48), Engine::Utility::randomInt(5, 28));
        }

        auto systemAction = events.getPressedKeyForPollKey();

        if(static_cast<Action> (systemAction) == Action::EXIT) {
            return 
                Engine::Core::SceneRequest
                {
                    static_cast<Engine::Core::SceneType> (SceneEnum::None),
                    Engine::Core::Operation::EXIT
                };
        }

        if(checkCollisionToSlef() || checkCollisionToWall(snakeHead)) {
            return
                Engine::Core::SceneRequest
                {
                    static_cast<Engine::Core::SceneType> (SceneEnum::GameOver),
                    Engine::Core::Operation::REPLACE
                };
        }
        
        return
            Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (SceneEnum::None),
                Engine::Core::Operation::NONE
            };
    }

    void GameplayScene::onRender(Engine::Render::Window& window) {
        for(auto& wall : m_walls) {
            window.draw(wall.getSpriteGrid());
        }
            
        window.draw(m_food.getSpriteGrid());
        drawSnake(window);
        window.writeLine(40, 1, std::format("score: {}", m_snake.getScore()));
        window.display();
    }

    void GameplayScene::onExit() {
        Engine::Input::i_Queue::clean_os_buffer();
        m_snake.m_snakeEvents.cleanKeyboardBuffer();
        m_snake.resetScore();
        m_food.setPosition(37, 17);
        m_snake.clear();
        m_snake.setup();
    }

    bool GameplayScene::checkCollisionToSlef() noexcept {
        return m_snake.didSelfCollide();
    }

    bool GameplayScene::checkCollisionToWall(Engine::Math::Rect<float> snakeHead) noexcept {
        for(const auto& wall : m_walls) {
            if(wall.getSpriteGrid().getGlobalBounds().intersect(snakeHead)) {
                return true;
            }
        }
        return false;
    }

    void GameplayScene::drawSnake(Engine::Render::Window &window) noexcept {
        const auto& snakeBody = m_snake.getSegments();
        for(std::size_t i = 0; i < snakeBody.size(); i++) {
            window.drawPoint(snakeBody[i], m_snake.sprite());
        }
    }

}
