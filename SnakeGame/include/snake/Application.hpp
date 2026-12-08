#pragma once

#include "engine/core/SceneManager.h"
#include "engine/render/Window.h"
#include "snake/GameStats.hpp"

namespace sg {

    class Application {
    private:
        Engine::Render::Window m_window;
        Engine::Core::SceneManager m_sceneManager;
        float m_fps {10.0f};
        ScoreStats m_stats {0, 0};
        bool m_isRunning = false;

    public:
        Application();

        void setFps(float fps) noexcept;

        void run();
        
    };

}