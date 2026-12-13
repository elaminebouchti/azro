#pragma once
#include <array>
#include <cstddef>
#include <cstdint>


namespace azro{
    enum class Key : std::uint8_t { Escape, Space, R, Up, Down, Left, Right, Ctrl, Z, Y,  Count};

    enum class MouseButton : std::uint8_t { Left, Middle, Right, Count };

    struct MousePos{float x; float y;};

    class Input{
        public:
        bool down(Key k) const;
        bool pressed(Key k) const;
        bool released(Key k) const;
        bool down(MouseButton b) const;
        bool pressed(MouseButton b) const;
        bool released(MouseButton b) const;
        MousePos mouse() const;

        void begin_frame();
        void key_event(Key k, bool is_down);
        void mouse_button_event(MouseButton b, bool is_down, float x, float y);
        void mouse_move_event(float x, float y);

        private:
        struct ButtonState{ bool down = false; bool pressed = false; bool released = false;};

        static void apply(ButtonState&s, bool is_down);

        std::array<ButtonState, static_cast<std::size_t>(Key::Count)> keys_{};
        std::array<ButtonState, static_cast<std::size_t>(MouseButton::Count)> buttons_{};
        MousePos mouse_{0.0f, 0.0f};  
    }; 
}
