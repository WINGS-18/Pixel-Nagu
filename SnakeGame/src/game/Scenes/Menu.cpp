#include "game/Scenes/Menu.h"
#include "engine/core/SceneRequest.h"
#include "game/GameConfig.h"
#include <iostream>

namespace sg {

    Engine::Core::SceneRequest MenuScene::onUpdate(Engine::Input::i_Queue& events, float dt) {
        std::cout << "press any key to play.........\n";

        auto key = events.getPressedKeyForWaitKey();

        if(static_cast<Action> (key) == Action::EXIT) {
            return 
                Engine::Core::SceneRequest
                {
                    static_cast<Engine::Core::SceneType> (SceneEnum::NONE),
                    Engine::Core::Operation::EXIT
                };
        }

        return 
            Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (SceneEnum::GAMEPLAY),
                Engine::Core::Operation::PUSH
            };
    }

}