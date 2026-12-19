#pragma once

#include "SpriteGrid.h"
#include "ctl/flat_array.hpp"
#include "ctl/flat_string.hpp"
#include "engine/math/vector2C.h"


namespace Engine::Render {
    
    class SpriteGrid;
    
    class Window {
    private:
        ctl::flat_array<char> m_frame;
        ctl::flat_string m_buffer;

    public:
        Window(std::size_t height, std::size_t width);

        void frameReset();
        
        void draw(const Render::SpriteGrid& sprite) noexcept;
        void drawPoint(int x, int y, char cell) noexcept;
        void drawPoint(Math::vector2f transform, char cell) noexcept;
        void writeLine(std::size_t horizontalPoint, std::size_t verticalPoint, const std::string& message);

        void makeBuffer();
        
        void display() noexcept;

    private:
        mutable bool m_open = false;
    
    public:
        bool isOpen() const noexcept;
        void close() const noexcept;
    };

}