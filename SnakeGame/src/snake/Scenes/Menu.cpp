#include "snake/Scenes/Menu.h"
#include "engine/core/SceneRequest.h"
#include "snake/GameConfig.h"

namespace sg {

    MenuScene::MenuScene(ScoreStats& stats)
        : m_stats(stats) {}

    Engine::Core::SceneRequest MenuScene::onUpdate(Engine::Input::i_Queue& events, float dt) {
        m_cooldown -=dt;

        if(m_cooldown <= 0) events.registerPress();

        auto key = events.getPressedKeyForPollKey();

        if(static_cast<Action>(key) == Action::EXIT) {
            return 
                Engine::Core::SceneRequest
                {
                    static_cast<Engine::Core::SceneType> (SceneEnum::NONE),
                    Engine::Core::Operation::EXIT
                };
        }

        if(static_cast<Action>(key) == Action::CONFIRM) {
            return 
                Engine::Core::SceneRequest
                {
                    static_cast<Engine::Core::SceneType> (SceneEnum::GAMEPLAY),
                    Engine::Core::Operation::PUSH
                };
        }

        return 
            Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (SceneEnum::NONE),
                Engine::Core::Operation::NONE
            };
    }

    void MenuScene::onRender(Engine::Render::Window& window) {
        window.writeLine(10, 12, "---------------------------");
        window.writeLine(10, 13, "|                         |");
        window.writeLine(10, 14, "|   PRESS SPACE TO PLAY   |");
        window.writeLine(10, 15, "|                         |");
        window.writeLine(10, 16, "|         QUIT [Q]        |");
        window.writeLine(10, 17, "|                         |");
        window.writeLine(10, 18, "---------------------------");

        window.display();
    }

    void MenuScene::onExit() {
        m_cooldown = 0.25f;
    }

}
