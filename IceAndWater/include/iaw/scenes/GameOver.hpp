#pragma once

#include "engine/core/IScene.h"
#include "engine/core/SceneRequest.h"

namespace iw {

    class GameOver : public Engine::Core::IScene {
    public:
        using IScene::IScene;

        virtual void onInit() override;
        virtual void onExit() override;
        virtual Engine::Core::SceneRequest onUpdate(Engine::Input::i_Queue& systemEvents, float dt) override;
        virtual void onRender(Engine::Render::Window& window) override;
    };

}