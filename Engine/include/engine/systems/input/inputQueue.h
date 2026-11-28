#pragma once

#include "ctl/ring_buffer.hpp"
#include "ctl/static_flat_map.hpp"
#include <cstdint>

namespace Engine::Input {

    using ActionId = std::uint32_t;

    static constexpr std::size_t MAX_SIZE = 20;

    //////////////////////////////
    ///////free functions/////////
    //////////////////////////////

    bool isKeyDown(int key) noexcept;

    class i_Queue {
    private:
        ctl::static_flat_map<int, ActionId, 20> m_bindings;
        ctl::ring_buffer<ActionId> m_keyboardBuffer;
        ActionId m_nullType;

    public:
        i_Queue(std::size_t size, ctl::static_flat_map<int, ActionId, 20> bindings, ActionId nullType = ActionId{});

        ActionId translateKey(int key) noexcept;
        
        void registerPress() noexcept;
        // bool noise(Action currAction, Action prevAction) noexcept;

        ActionId getPressedKeyForPollKey() noexcept;
        ActionId getPressedKeyForWaitKey() noexcept;

        static void clean_os_buffer() noexcept;
        void cleanKeyboardBuffer() noexcept;

        // void clearInputBuffers() noexcept;

        bool isKeyDown(int key) noexcept;

        bool empty() const noexcept;
    };

}