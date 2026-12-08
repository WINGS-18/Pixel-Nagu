#include "snake/Scenes/GameOver.h"
#include "engine/core/SceneRequest.h"
#include "snake/GameConfig.h"
#include "engine/systems/input/inputQueue.h"
#include <format>

namespace sg {

    GameOver::GameOver(ScoreStats& stats)
        : m_stats(stats) {}

    Engine::Core::SceneRequest GameOver::onUpdate(Engine::Input::i_Queue& events, float dt) {
        m_cooldown -=dt;

        if(m_cooldown <= 0) events.registerPress();

        auto key = events.getPressedKeyForPollKey();

        if(static_cast<Action> (key) == Action::EXIT) {
            return 
                Engine::Core::SceneRequest
                {
                    static_cast<Engine::Core::SceneType> (SceneEnum::NONE),
                    Engine::Core::Operation::EXIT
                };
        }

        if(static_cast<Action> (key) == Action::BACK) {
            return 
                Engine::Core::SceneRequest
                {
                    static_cast<Engine::Core::SceneType> (SceneEnum::MENU),
                    Engine::Core::Operation::POP
                };
        }

        return 
            Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (SceneEnum::NONE),
                Engine::Core::Operation::NONE
            };
    }

    void GameOver::onRender(Engine::Render::Window& window) {
        window.writeLine(10, 11, "---------------------------");
        window.writeLine(10, 12, "|                         |");
        window.writeLine(10, 13, std::format("|        SCORE: {}         |", m_stats.currentScore));
        window.writeLine(10, 14, std::format("|     HIGHEST SCORE: {}    |", m_stats.highScore));
        window.writeLine(10, 15, "|                         |");
        window.writeLine(10, 16, "|    PRESS [M] TO RETURN  |");
        window.writeLine(10, 17, "|         TO MENU         |");
        window.writeLine(10, 18, "|                         |");
        window.writeLine(10, 19, "|         QUIT [Q]        |");
        window.writeLine(10, 20, "|                         |");
        window.writeLine(10, 21, "---------------------------");

        window.display();
    }

    void GameOver::onExit() {
        m_cooldown = 0.25f;
    }

}
