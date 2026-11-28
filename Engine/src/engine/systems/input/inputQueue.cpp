#include "engine/systems/input/inputQueue.h"
#include "engine/assets/Utilities.h"
#include <windows.h>

namespace Engine::Input {

    i_Queue::i_Queue(std::size_t size, ctl::static_flat_map<int, ActionId, 20> bindings, ActionId nullType)
        : m_bindings(bindings), m_keyboardBuffer(size), m_nullType(nullType) {}

    ActionId i_Queue::translateKey(int key) noexcept {
        
        if(m_bindings.contains(key)) {
            return m_bindings.at(key);
        }

        return m_nullType;
    }

    void i_Queue::registerPress() noexcept {
        
        for(int key : m_bindings.keys()) {
            if(Input::isKeyDown(key)) {
                m_keyboardBuffer.push(m_bindings.at(key));
            }
        }

    }

    ActionId i_Queue::getPressedKeyForPollKey() noexcept {
        if(m_keyboardBuffer.empty()) {
            return m_nullType;
        }

        auto ActionId = m_keyboardBuffer.front();  //fix : passing head meant head + head index which caused bugs.
        m_keyboardBuffer.pop();
        return ActionId;
    }

    ActionId i_Queue::getPressedKeyForWaitKey() noexcept {
        return translateKey(Utility::waitKey());
    }

    void i_Queue::clean_os_buffer() noexcept {
        while(Utility::pollKey() != '\0') {
            
        }
    }

    void i_Queue::cleanKeyboardBuffer() noexcept {
        m_keyboardBuffer.clear();
    }

    bool i_Queue::empty() const noexcept {
        return m_keyboardBuffer.empty();
    }

    //////////////////////////////
    ///////free functions/////////
    //////////////////////////////
    bool isKeyDown(int key) noexcept {
        return (GetAsyncKeyState(key) & 0x8000) != 0;
    }

}