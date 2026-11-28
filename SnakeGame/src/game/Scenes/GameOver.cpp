#include "engine/core/SceneManager.h"
#include "game/Scenes/GameOver.h"
#include "engine/assets/Utilities.h"
#include "engine/systems/input/inputQueue.h"
#include <iostream>

namespace sg {

    void GameOver::onInit() {

    }

    void GameOver::onExit() {
        
    }

    void GameOver::onUpdate(Engine::Core::SceneManager& sceneManager, Engine::Input::i_Queue& events, std::uint64_t tick, float dt) {

        std::cout << "press any key to return to menu....\n";
        auto key = Engine::Utility::waitKey();
        
        auto translatedKey = events.translateKey(key - 32);
        
        if(static_cast<Engine::Core::Action> (translatedKey) == Engine::Core::Action::EXIT) {
            sceneManager.isRunning = false;
            return;
        }
        
        sceneManager.popScene();
    }

    void GameOver::onRender(Engine::Render::Window& window) {
    
    }

}