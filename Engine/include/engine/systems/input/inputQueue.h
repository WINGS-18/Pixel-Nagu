#pragma once

#include "InputConfig.hpp"
#include "ctl/ring_buffer.hpp"
#include "ctl/static_flat_map.hpp"

#include "engine/systems/input/InputConfig.hpp"

#include <cstdint>

namespace Engine::Input {

    bool isKeyDown(int key) noexcept;

    class i_Queue {
    private:
        ctl::static_flat_map<int, KeyAction, MAX_KEYS_SIZE> m_bindings;
        ctl::ring_buffer<ActionId> m_keyboardBuffer;
        ActionId m_nullType;

    public:
        i_Queue(std::size_t size, ctl::static_flat_map<int, KeyAction, MAX_KEYS_SIZE> bindings, ActionId nullType = ActionId{});

        ActionId translateKey(int key) noexcept;
        
        void registerPress() noexcept;
        // bool noise(Action currAction, Action prevAction) noexcept;

        ActionId getPressedKeyForPollKey() noexcept;
        ActionId getPressedKeyForWaitKey() noexcept;

        static void clean_os_buffer() noexcept;
        void cleanKeyboardBuffer() noexcept;

        bool empty() const noexcept;
    };

}
