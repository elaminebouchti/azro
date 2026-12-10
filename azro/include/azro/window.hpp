#pragma once

#include <string>
#include <cstdint>
#include <memory>
#include "azro/input.hpp"

struct SDL_Window;
struct SDL_GLContextState;

namespace azro{

    struct SDL_WindowDeleter{
        void operator()(SDL_Window* window) const;
    };
    

    struct SDL_GLContextStateDeleter{
        void operator()(SDL_GLContextState* context) const;
    };

    class Window{
        public:
        Window(const std::string& title, int width, int height);
        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;
        void poll_events();
        bool should_close()const;
        void clear(std::uint8_t r, std::uint8_t g, std::uint8_t b);
        void present();
        const Input& input() const;
           
        private:
        std::uint64_t frame_count_ = 0;
        std::uint64_t last_time_ = 0;
        bool quit_requested_ = false;
        std::unique_ptr<SDL_Window, SDL_WindowDeleter> window_;
        std::unique_ptr<SDL_GLContextState, SDL_GLContextStateDeleter> context_;
        Input input_;
    };
}
