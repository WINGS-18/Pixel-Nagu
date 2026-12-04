#include "engine/core/SceneManager.h"
#include "engine/core/Time.h"
#include "engine/assets/Utilities.h"
#include "game/Scenes/Gameplay.h"
#include "game/Application.hpp"
#include "game/Scenes/Menu.h"
#include "game/Scenes/GameOver.h"
#include "game/Scenes/SceneAssests.h"

namespace sg {

    Application::Application()
        : m_window(30, 50), m_isRunning(true) {
            auto menu = std::make_unique<sg::MenuScene> ();
            auto gameplay = std::make_unique<sg::GameplayScene> ();
            auto gameover = std::make_unique<sg::GameOver> ();

            m_sceneManager.registerScene(static_cast<Engine::Core::SceneType> (sg::SceneEnum::MenuScene), std::move(menu));
            m_sceneManager.registerScene(static_cast<Engine::Core::SceneType> (sg::SceneEnum::GameplayScene), std::move(gameplay));
            m_sceneManager.registerScene(static_cast<Engine::Core::SceneType> (sg::SceneEnum::GameOver), std::move(gameover));

    }

    void Application::setFps(float fps) noexcept {
        m_fps = fps;
    }

    void Application::run() {
        float sleep = 1000 / m_fps;
        auto& timer = Engine::Time::getTime();
        Engine::Input::i_Queue events(1, {{'q', static_cast<std::uint32_t>(Action::EXIT)}}, 5);

        auto scene = m_sceneManager.manage(
            Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (SceneEnum::MenuScene),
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
