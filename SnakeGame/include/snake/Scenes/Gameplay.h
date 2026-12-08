#pragma once

#include "engine/core/IScene.h"
#include "engine/render/Window.h"
#include "snake/entities/Snake.h"
#include "snake/entities/Wall.h"
#include "snake/GameStats.hpp"

namespace sg {

    class GameplayScene : public Engine::Core::IScene {
    private:
        Snake m_snake;
        std::vector<Wall> m_walls;
        Food m_food;
        ScoreStats& m_stats;

    public:
        GameplayScene(ScoreStats& stats);

        virtual void onInit() override;
        virtual Engine::Core::SceneRequest onUpdate(Engine::Input::i_Queue& events, float dt) override;
        virtual void onRender(Engine::Render::Window& window) override;
        virtual void onExit() override;

        bool checkCollisionToSelf() noexcept;
        bool checkCollisionToWall(Engine::Math::Rect<float> snakeHead) noexcept;
        void drawSnake(Engine::Render::Window& window) noexcept;

    };

}