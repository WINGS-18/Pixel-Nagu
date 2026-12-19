#include "engine/core/SceneManager.h"
#include "iaw/scenes/Menu.hpp"
#include "engine/assets/Utilities.h"
#include "engine/core/SceneRequest.h"
#include "iaw/GameConfig.hpp"
#include "engine/systems/input/inputQueue.h"
#include <iostream>

namespace iw {

    void MenuScene::onInit() {
        
    }

    void MenuScene::onExit() {
        
    }

    Engine::Core::SceneRequest MenuScene::onUpdate(Engine::Input::i_Queue& events, float dt) {
        std::cout << "press any key to play.........\n";
        // auto key = events.getPressedKeyForWaitKey();

        // if(key == Engine::Input::Action::EXIT) {
        //     sceneManager.isRunning = false;
        //     return;
        // }
        return
        Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (SceneEnum::NONE),
                Engine::Core::Operation::NONE
            };
    }

    void MenuScene::onRender(Engine::Render::Window& window) {

    }

}