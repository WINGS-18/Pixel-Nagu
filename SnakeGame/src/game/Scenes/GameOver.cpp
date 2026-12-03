#include "game/Scenes/GameOver.h"
#include "engine/core/SceneRequest.h"
#include "game/Scenes/SceneAssests.h"
#include "engine/systems/input/inputQueue.h"
#include <iostream>

namespace sg {

    Engine::Core::SceneRequest GameOver::onUpdate(Engine::Input::i_Queue& events, float dt) {

        std::cout << "press any key to return to menu....\n";
        auto key = events.getPressedKeyForWaitKey();

        if(static_cast<Action> (key) == Action::EXIT) {
            return 
                Engine::Core::SceneRequest
                {
                    static_cast<Engine::Core::SceneType> (SceneEnum::None),
                    Engine::Core::Operation::EXIT
                };
        }

        return 
            Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (SceneEnum::MenuScene),
                Engine::Core::Operation::POP
            };
    }

}
