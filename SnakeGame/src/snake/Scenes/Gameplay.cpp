#include "snake/Scenes/Gameplay.h"
#include "engine/core/SceneRequest.h"
#include "engine/systems/input/inputQueue.h"
#include "engine/assets/Utilities.h"
#include "snake/GameConfig.h"
#include <format>

namespace sg {

    GameplayScene::GameplayScene(ScoreStats& stats) :

        m_snake(MAX_SNAKE_CAPACITY), m_food({{'a'}}), m_stats(stats) {

        m_walls = {sg::Wall{GRID_ROWS, 1, '#'}, sg::Wall{1, GRID_COLS, '#'}, sg::Wall{GRID_ROWS, 1, '#'}, sg::Wall{1, GRID_COLS, '#'}};
    }

    void GameplayScene::onInit() {

        m_food.setPosition(START_POS_FOOD_X, START_POS_FOOD_Y);

        m_walls[0].setPosition(PLAY_MIN_X - 1, PLAY_MIN_Y - 1);
        m_walls[1].setPosition(PLAY_MIN_X - 1, PLAY_MIN_Y - 1);
        m_walls[2].setPosition(PLAY_MAX_X, PLAY_MIN_Y - 1);
        m_walls[3].setPosition(PLAY_MIN_X - 1, PLAY_MAX_Y);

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
            m_food.setPosition(Engine::Utility::randomInt(PLAY_MIN_X, PLAY_MAX_X), Engine::Utility::randomInt(PLAY_MIN_Y, PLAY_MAX_Y));
        }

        auto systemAction = events.getPressedKeyForPollKey();

        if(static_cast<Action> (systemAction) == Action::EXIT) {
            return 
                Engine::Core::SceneRequest
                {
                    static_cast<Engine::Core::SceneType> (SceneEnum::NONE),
                    Engine::Core::Operation::EXIT
                };
        }

        if(checkCollisionToSelf() || checkCollisionToWall(snakeHead)) {
            return
                Engine::Core::SceneRequest
                {
                    static_cast<Engine::Core::SceneType> (SceneEnum::GAME_OVER),
                    Engine::Core::Operation::REPLACE
                };
        }
        
        return
            Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (SceneEnum::NONE),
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

        m_stats.currentScore = m_snake.getScore();
        if(m_stats.currentScore > m_stats.highScore)  m_stats.highScore = m_stats.currentScore;
        m_snake.resetScore();
        
        m_snake.clear();
    }

    bool GameplayScene::checkCollisionToSelf() noexcept {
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
