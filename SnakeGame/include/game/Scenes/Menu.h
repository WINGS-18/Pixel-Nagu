#pragma once

#include "engine/core/IScene.h"


namespace sg {

    class MenuScene : public Engine::Core::IScene {
    public:
        using IScene::IScene;

        virtual Engine::Core::SceneRequest onUpdate(Engine::Input::i_Queue& events, float dt) override;
    };

}