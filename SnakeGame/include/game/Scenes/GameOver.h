#pragma once

#include "engine/core/IScene.h"
#include "engine/systems/input/inputQueue.h"
#include "game/entities/Snake.h"

namespace sg {

    class GameOver : public Engine::Core::IScene {
    public:
        using IScene::IScene;

        virtual Engine::Core::SceneRequest onUpdate(Engine::Input::i_Queue& events, float dt) override;

    };

}