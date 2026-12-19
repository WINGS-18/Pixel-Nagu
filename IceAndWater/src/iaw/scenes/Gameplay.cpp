#include "iaw/scenes/Gameplay.hpp"
#include "engine/core/SceneRequest.h"
#include "engine/systems/input/inputQueue.h"

#include "iaw/GameConfig.hpp"
#include "iaw/entities/Player.hpp"

namespace iw {

    GameplayScene::GameplayScene()
        : m_players({Player{{{'O'}}, Roles::WATTAGURL, States::Water}}) {}

    void GameplayScene::onInit() {
        //m_players[0].launch(8.0f);
    }

    Engine::Core::SceneRequest GameplayScene::onUpdate(Engine::Input::i_Queue& events, float dt) {
        
        m_players[0].updateVelocity(dt);
        m_players[0].move(dt);

return
        Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (SceneEnum::NONE),
                Engine::Core::Operation::NONE
            };    }

    void GameplayScene::onRender(Engine::Render::Window& window) {
        window.draw(m_players[0].getBody());
        window.display();
    }

    void GameplayScene::onExit() {
        
    }

    void GameplayScene::handleInput() noexcept {
        // for(auto& player : m_players) {
            
        // }
    }

}