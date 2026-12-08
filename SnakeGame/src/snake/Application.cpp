#include "engine/core/SceneManager.h"
#include "engine/core/Time.h"
#include "engine/assets/Utilities.h"
#include "snake/Scenes/Gameplay.h"
#include "snake/Application.hpp"
#include "snake/Scenes/Menu.h"
#include "snake/Scenes/GameOver.h"
#include "snake/GameConfig.h"

namespace sg {

    Application::Application()
        : m_window(GRID_ROWS, GRID_COLS), m_isRunning(true) {
            auto menu = std::make_unique<sg::MenuScene> (m_stats);
            auto gameplay = std::make_unique<sg::GameplayScene> (m_stats);
            auto gameover = std::make_unique<sg::GameOver> (m_stats);

            m_sceneManager.registerScene(static_cast<Engine::Core::SceneType> (sg::SceneEnum::MENU), std::move(menu));
            m_sceneManager.registerScene(static_cast<Engine::Core::SceneType> (sg::SceneEnum::GAMEPLAY), std::move(gameplay));
            m_sceneManager.registerScene(static_cast<Engine::Core::SceneType> (sg::SceneEnum::GAME_OVER), std::move(gameover));

    }

    void Application::setFps(float fps) noexcept {
        m_fps = fps;
    }

    void Application::run() {
        float sleep = 1000 / m_fps;
        auto& timer = Engine::Time::getTime();
        Engine::Input::i_Queue events(4, SYSTEM_BINDINGS, NULL_SYSTEM_BINDING);

        auto scene = m_sceneManager.manage(
            Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (SceneEnum::MENU),
                Engine::Core::Operation::PUSH
            }
        );

        while(m_isRunning) {
            timer.startFrame();
            auto request = scene->onUpdate(events, timer.delta());
            scene->onRender(m_window);
            events.cleanKeyboardBuffer();
            timer.sleepUntil(sleep);
            Engine::Utility::clearScreen();
            m_window.frameReset();
            
            scene = m_sceneManager.manage(request);

            if(scene == nullptr) {
                m_isRunning = false;
            }
        }
    }

}
