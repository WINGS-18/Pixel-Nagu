#pragma once

#include <string>
#include "SceneRequest.h"
#include "engine/render/Window.h"
#include "engine/systems/input/inputQueue.h"
#include "engine/core/SceneRequest.h"

namespace Engine::Input {
    class i_Queue;
}

namespace Engine::Core {

    class SceneManager;

    class IScene {
    public:
        virtual ~IScene() = default;
        virtual void onInit() {};
        virtual SceneRequest onUpdate(Input::i_Queue& systemQueue, float dt) = 0;
        virtual void onRender(Render::Window& window) {};
        virtual void onExit() {};
    };

}