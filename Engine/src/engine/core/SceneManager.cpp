#include "engine/core/SceneManager.h"

namespace Engine::Core {

    void SceneManager::registerScene(SceneType id, std::unique_ptr<IScene> scene) {
        if(m_scenes.contains(id))   return;

        m_scenes.insert(id, std::move(scene));
    }

    IScene* SceneManager::activeScene() {
        if(!m_stack.empty()) {
            return m_stack.back();
        }

        return nullptr;
    }

    IScene* SceneManager::manage(SceneRequest request) {
        
        switch(request.m_operation) {

            case Operation::PUSH :
                push(request.m_sceneType);
                break;

            case Operation::POP :
                popTill(request.m_sceneType);
                break;

            case Operation::REPLACE :
                replace(request.m_sceneType);
                break;

            case Operation::EXIT :
                while(!m_stack.empty()) pop();
                break;

            case Operation::NONE :
                break;

        }

        return activeScene();
    }

    void SceneManager::push(SceneType id) {

        if(!m_scenes.contains(id))  return;

        IScene* currentScene = m_scenes.at(id).get();

        if(currentScene != nullptr) {
            currentScene->onInit();
            m_stack.push_back(currentScene);
        }
    }

    void SceneManager::popTill(SceneType id) {

        if(!m_scenes.contains(id)) return;

        bool found = false;

        IScene* targetScene = m_scenes.at(id).get();
        
        while(!m_stack.empty()) {
            if(m_stack.back() == targetScene) {
                found = true;
            }
            
            if(found) {
                return;
            }

            pop();
        }
        
    }

    void SceneManager::pop() {
        if(!m_stack.empty()) {
            m_stack.back()->onExit();
            m_stack.pop_back();
        }
    }

    void SceneManager::replace(SceneType id) {

        if(!m_scenes.contains(id)) return;

        pop();
        push(id);
    }

}