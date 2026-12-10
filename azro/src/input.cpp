#include "azro/input.hpp"


namespace{
    template <typename E> std::size_t idx(E e){return static_cast<std::size_t>(e);}
}

void azro::Input::begin_frame(){
    for(auto& x: keys_){
        x.pressed = false;
        x.released = false;
    }
    for(auto& x: buttons_){
        x.pressed = false;
        x.released = false;
    }
}

void azro::Input::apply(azro::Input::ButtonState &s, bool is_down){
    if(is_down){
        if(!s.down){
            s.pressed = true;
            s.down = true;
        }
    }
    else{
        if(s.down){
            s.released = true;
            s.down = false;
        }
    }
}

void azro::Input::key_event(azro::Key k, bool is_down){
    apply(keys_[idx(k)], is_down);
}

void azro::Input::mouse_button_event(azro::MouseButton b, bool is_down, float x, float y){
    mouse_.x = x;
    mouse_.y = y;
    apply(buttons_[idx(b)], is_down);
}

void azro::Input::mouse_move_event(float x, float y){
    mouse_.x = x;
    mouse_.y = y;
}

bool azro::Input::down(Key k) const{
    return keys_[idx(k)].down;
}

bool azro::Input::released(Key k) const{
    return keys_[idx(k)].released;
}

bool azro::Input::pressed(Key k) const{
    return keys_[idx(k)].pressed;
}

bool azro::Input::down(MouseButton b) const{
    return buttons_[idx(b)].down;
}

bool azro::Input::released(MouseButton b) const{
    return buttons_[idx(b)].released;
}

bool azro::Input::pressed(MouseButton b) const{
    return buttons_[idx(b)].pressed;
}

azro::MousePos azro::Input::mouse() const{
    return mouse_;
}

