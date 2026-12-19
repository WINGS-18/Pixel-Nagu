#include "engine/core/SceneManager.h"
#include "iaw/scenes/GameOver.hpp"
#include "engine/assets/Utilities.h"
#include "engine/core/SceneRequest.h"
#include "iaw/GameConfig.hpp"
#include "engine/systems/input/inputQueue.h"
#include <iostream>

namespace iw {

    void GameOver::onInit() {

    }

    void GameOver::onExit() {
        
    }

    Engine::Core::SceneRequest GameOver::onUpdate(Engine::Input::i_Queue& events, float dt) {

        std::cout << "press any key to return to menu....\n";
        // auto key = Engine::Utility::waitKey();
        
        // auto translatedKey = events.translateKey(key - 32);
        
        // if(translatedKey == Engine::Input::Action::EXIT) {
        //     sceneManager.isRunning = false;
        //     return;
        // }
        
        // sceneManager.popScene();

return
        Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (SceneEnum::NONE),
                Engine::Core::Operation::NONE
            };    }

    void GameOver::onRender(Engine::Render::Window& window) {
    
    }

}