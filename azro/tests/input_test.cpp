#include <iostream>
#include <stdexcept>
#include <format>
#include "azro/input.hpp"

int failures = 0;
void check(bool ok, const char* what){
    if(!ok){
        std::cerr << "FAIL : " << what << "\n";
        ++failures;
    }
}

int main(){

    azro::Input input;

    input.begin_frame();
    check(!input.down(azro::Key::Space), "Space is not down");
    check(!input.pressed(azro::Key::Space), "Space is not pressed");
    check(!input.released(azro::Key::Space), "Space is not released");
    check(input.mouse().x == 0.0f && input.mouse().y == 0.0f, "mouse at (0,0)");

    input.begin_frame();
    input.key_event(azro::Key::Space, true);
    check(input.down(azro::Key::Space), "Space is down");
    check(input.pressed(azro::Key::Space), "Space is pressed");
    check(!input.released(azro::Key::Space), "Space is not released");

    input.begin_frame();
    input.key_event(azro::Key::Space, true);
    check(input.down(azro::Key::Space), "Space is down");
    check(!input.pressed(azro::Key::Space), "Space is not pressed");
    
    input.begin_frame();
    input.key_event(azro::Key::Space, false);
    check(input.released(azro::Key::Space), "Space is released");
    check(!input.down(azro::Key::Space), "Space is not down");
    check(!input.pressed(azro::Key::Space), "Space is not pressed");

    input.begin_frame();
    check(!input.down(azro::Key::Space), "Space is not down");
    check(!input.pressed(azro::Key::Space), "Space is not pressed");
    check(!input.released(azro::Key::Space), "Space is not released");

    input.begin_frame();
    input.key_event(azro::Key::R, true);
    input.key_event(azro::Key::R, false);
    check(!input.down(azro::Key::R), "R is not down");
    check(input.released(azro::Key::R), "R is released");
    check(input.pressed(azro::Key::R), "R is pressed");

    input.begin_frame();
    input.mouse_button_event(azro::MouseButton::Left, true, 250, 50);
    check(input.down(azro::MouseButton::Left), "left is down");
    check(input.pressed(azro::MouseButton::Left), "left is pressed");
    check(!input.pressed(azro::MouseButton::Right), "right is not pressed");
    check(input.mouse().x == 250 && input.mouse().y == 50, "mouse at (250, 50)");

    input.begin_frame();
    input.mouse_move_event(10, 20);
    check(input.down(azro::MouseButton::Left), "Left is still down");
    check(!input.pressed(azro::MouseButton::Left), "Left is not pressed");
    check(input.mouse().x == 10 && input.mouse().y == 20, "mouse at (10, 20)");

    input.begin_frame();
    input.mouse_button_event(azro::MouseButton::Left, false, 250, 50);
    check(input.released(azro::MouseButton::Left), "left is released");
    check(!input.down(azro::MouseButton::Left), "left is not down");

    return failures == 0 ? 0 : 1;
}
