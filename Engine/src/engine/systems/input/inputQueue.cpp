#include "engine/systems/input/inputQueue.h"
#include "engine/assets/Utilities.h"
#include <cstddef>
#include <windows.h>

namespace Engine::Input {

    i_Queue::i_Queue(std::size_t size, ctl::static_flat_map<int, KeyAction, MAX_KEYS_SIZE> bindings, ActionId nullType)
        : m_bindings(bindings), m_keyboardBuffer(size), m_nullType(nullType) {}

    ActionId i_Queue::translateKey(int key) noexcept {
        
        if(m_bindings.contains(key)) {
            return m_bindings.at(key).id;
        }

        return m_nullType;
    }

    void i_Queue::registerPress() noexcept {
        
        for(std::size_t i = 0; i < m_bindings.size(); i++) {
            if(isKeyDown(m_bindings.keys()[i])) {
                m_keyboardBuffer.push(m_bindings.values()[i].id);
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
