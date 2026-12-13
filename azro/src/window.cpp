#include "azro/window.hpp"
#include "gl/gl.hpp"
#include <SDL3/SDL.h>
#include <stdexcept>
#include <iostream>
#include <optional>


namespace{
    std::optional<azro::Key> to_key(SDL_Keycode k){
        if(k == SDLK_ESCAPE) return azro::Key::Escape;
        if(k == SDLK_SPACE) return azro::Key::Space;
        if(k == SDLK_R) return azro::Key::R;
        if(k == SDLK_UP) return azro::Key::Up;
        if(k == SDLK_DOWN) return azro::Key::Down;
        if(k == SDLK_LEFT) return azro::Key::Left;
        if(k == SDLK_RIGHT) return azro::Key::Right;
        if(k == SDLK_LCTRL || k == SDLK_RCTRL) return azro::Key::Ctrl;
        if(k == SDLK_Y) return azro::Key::Y;
        if(k == SDLK_Z) return azro::Key::Z;
        return std::nullopt;
    }
    std::optional<azro::MouseButton> to_button(Uint8 b){
        if(b == SDL_BUTTON_LEFT) return azro::MouseButton::Left;
        if(b == SDL_BUTTON_RIGHT) return azro::MouseButton::Right;
        if(b == SDL_BUTTON_MIDDLE) return azro::MouseButton::Middle;
        return std::nullopt;
    }
}

void azro::SDL_WindowDeleter::operator()(SDL_Window* window) const{
    SDL_DestroyWindow(window);
}

void azro::SDL_GLContextStateDeleter::operator()(SDL_GLContextState* context)const{
    SDL_GL_DestroyContext(context);
}

azro::Window::Window(const std::string& title, int width, int height){
    // Request
    if(!SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3)) throw std::runtime_error("Error : Major is not accessible ");
    if(!SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3)) throw std::runtime_error("Error : Minor is not accessible");
    if(!SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE)) throw std::runtime_error("Error : Context Profile Mask or Context profile Core is is not accessible");
    if(!SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1)) throw std::runtime_error("Error : Double Buffer Failed");

    window_.reset(SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_OPENGL));
    if(!window_) throw std::runtime_error(std::string("SDL_CreateWindow failed: ") + SDL_GetError());
    context_.reset(SDL_GL_CreateContext(window_.get()));
    if(!context_) throw std::runtime_error(std::string("Context creation failed : ") + SDL_GetError());
    if(!SDL_GL_MakeCurrent(window_.get(), context_.get())) throw std::runtime_error(std::string("window cannot currently be made : ") + SDL_GetError());
    gl::load_functions();
    gl::print_info();
    gl::Viewport(0, 0, width, height);
    if(!SDL_GL_SetSwapInterval(1)) std::cerr<<"SDL_GL_SetSwapInterval failed : " << SDL_GetError() << "\n";


    // initialize the timer 
    last_time_ = SDL_GetTicks();
}

const azro::Input& azro::Window::input() const{
    return input_;
}


void azro::Window::poll_events(){
    SDL_Event e;
    input_.begin_frame();
    while(SDL_PollEvent(&e)){
        switch(e.type){
            case SDL_EVENT_QUIT:
                quit_requested_ = true;
                break;
            case SDL_EVENT_KEY_UP:
            case SDL_EVENT_KEY_DOWN:
                if(const auto k = to_key(e.key.key)) input_.key_event(*k, e.key.down);
                break;
            case SDL_EVENT_MOUSE_MOTION:
                input_.mouse_move_event(e.motion.x, e.motion.y);
                break;
            case SDL_EVENT_MOUSE_BUTTON_UP:
            case SDL_EVENT_MOUSE_BUTTON_DOWN:
                if(const auto k = to_button(e.button.button)) input_.mouse_button_event(*k, e.button.down, e.button.x, e.button.y);
                break;
        }
    }
}

bool azro::Window::should_close()const{
    return quit_requested_;
}

void azro::Window::clear(std::uint8_t r, std::uint8_t g, std::uint8_t b){
    // converting the color value to values between 0 and 1
    float rf = static_cast<float>(r) / 255.0f;
    float gf = static_cast<float>(g) / 255.0f;
    float bf = static_cast<float>(b) / 255.0f;

    gl::ClearColor(rf, gf, bf, 1.0f);
    gl::Clear(gl::COLOR_BUFFER_BIT);
}

void azro::Window::present(){
    frame_count_++;
    std::uint64_t current_time = SDL_GetTicks();
    if(current_time - last_time_ >= 1000){
        float elapsed_sec = static_cast<float>(current_time - last_time_) / 1000.0f;
        float fps = static_cast<float>(frame_count_) / elapsed_sec;

        std::string title = "azro Engine | FPS: " + std::to_string(static_cast<int>(fps));
        // reset for the next second
        SDL_SetWindowTitle(window_.get(), title.c_str());
        frame_count_ = 0;
        last_time_ = current_time;
    }
    SDL_GL_SwapWindow(window_.get());

}
