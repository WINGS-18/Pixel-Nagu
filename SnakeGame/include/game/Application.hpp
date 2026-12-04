#pragma once

#include "engine/core/SceneManager.h"
#include "engine/render/Window.h"

namespace sg {

    class Application {
    private:
        Engine::Render::Window m_window;
        Engine::Core::SceneManager m_sceneManager;
        float m_fps;
        bool m_isRunning = false;

    public:
        Application();

        void setFps(float fps) noexcept;

        void run();
        
    };

}