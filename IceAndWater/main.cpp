#include "engine/core/SceneManager.h"
#include "iaw/scenes/Menu.hpp"
#include "iaw/scenes/Gameplay.hpp"
#include "iaw/scenes/GameOver.hpp"
#include "iaw/GameConfig.hpp"
#include <memory>
#include "engine/core/Time.h"
#include "engine/assets/Utilities.h"

int main() {
    
    auto menu = std::make_unique<iw::MenuScene> ();
    auto gameplay = std::make_unique<iw::GameplayScene> ();
    auto gameover = std::make_unique<iw::GameOver> ();

    Engine::Core::SceneManager sm;

    sm.registerScene(static_cast<Engine::Core::SceneType> (iw::SceneEnum::MENU), std::move(menu));
    sm.registerScene(static_cast<Engine::Core::SceneType> (iw::SceneEnum::GAMEPLAY), std::move(gameplay));
    sm.registerScene(static_cast<Engine::Core::SceneType> (iw::SceneEnum::GAME_OVER), std::move(gameover));

    Engine::Render::Window window(30, 60);

        float sleep = 1000 / 30;
        auto& timer = Engine::Time::getTime();
        Engine::Input::i_Queue events(1, {{'q', 1}}, 4);

        auto scene = sm.manage(
            Engine::Core::SceneRequest
            {
                static_cast<Engine::Core::SceneType> (iw::SceneEnum::GAMEPLAY),
                Engine::Core::Operation::PUSH
            }
        );

        while(true) {
            timer.startFrame();
            scene->onUpdate(events, timer.delta());
            scene->onRender(window);
            //events.cleanKeyboardBuffer();
            timer.sleepUntil(sleep);
            Engine::Utility::clearScreen();
            window.frameReset();
            
            // scene = m_sceneManager.manage(request);

            // if(scene == nullptr) {
            //     m_isRunning = false;
            // }
        }

}