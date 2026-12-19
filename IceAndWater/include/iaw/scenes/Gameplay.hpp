#pragma once

#include "engine/core/IScene.h"
#include "engine/core/SceneRequest.h"
#include "iaw/entities/Player.hpp"
#include <vector>

namespace iw {

    class GameplayScene : public Engine::Core::IScene {
    private:
        std::vector<Player> m_players;

    public:
        GameplayScene();

        virtual void onInit() override;
        virtual Engine::Core::SceneRequest onUpdate(Engine::Input::i_Queue& events, float dt) override;
        virtual void onRender(Engine::Render::Window& window) override;
        virtual void onExit() override;
        
        void handleInput() noexcept;

    };

}