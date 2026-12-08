#pragma once

#include "engine/core/IScene.h"
#include "engine/systems/input/inputQueue.h"
#include "snake/entities/Snake.h"
#include "snake/GameStats.hpp"

namespace sg {

    class GameOver : public Engine::Core::IScene {
    private:
        float m_cooldown {0.25f};
        ScoreStats& m_stats;

    public:
        GameOver(ScoreStats& stats);

        virtual Engine::Core::SceneRequest onUpdate(Engine::Input::i_Queue& events, float dt) override;
        virtual void onRender(Engine::Render::Window& window) override;
        virtual void onExit() override;
    };

}