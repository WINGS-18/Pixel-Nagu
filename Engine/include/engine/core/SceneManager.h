#pragma once

#include <cstddef>
#include <cstdint>
#include "IScene.h"
#include "SceneRequest.h"
#include "ctl/static_flat_map.hpp"
#include <memory>
#include "engine/core/IScene.h"

namespace Engine::Core {

    static constexpr std::size_t MAX_SCENES = 10;

    using SceneType = std::uint32_t;

    class SceneManager {
    private:
        ctl::static_flat_map<SceneType, std::unique_ptr<IScene>, MAX_SCENES> m_scenes;
        std::vector<IScene*> m_stack;

    public:
        bool isRunning = true;
    
    public:
        SceneManager() = default;

        IScene* activeScene();
        void registerScene(SceneType id, std::unique_ptr<IScene> scenePtr);
        IScene* manage(SceneRequest request);

    private:
        void push(SceneType id);
        void pop();
        void popTill(SceneType id);
        void replace(SceneType id);

    };

}