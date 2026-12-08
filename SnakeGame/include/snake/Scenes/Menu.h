#pragma once

#include "engine/core/IScene.h"
#include "snake/GameStats.hpp"


namespace sg {

    class MenuScene : public Engine::Core::IScene {
    private:
        float m_cooldown {0.25f};
        ScoreStats& m_stats;

    public:
        MenuScene(ScoreStats& stats);

        virtual Engine::Core::SceneRequest onUpdate(Engine::Input::i_Queue& events, float dt) override;
        virtual void onRender(Engine::Render::Window& window) override;
        virtual void onExit() override;
    };

}