#include "azro/input.hpp"
#include <doctest/doctest.h>


TEST_CASE("a new Input has nothing down and the mouse at (0,0)"){
    azro::Input input;
    input.begin_frame();
    CHECK_FALSE(input.down(azro::Key::Space));
    CHECK_FALSE(input.pressed(azro::Key::Space));
    CHECK_FALSE(input.released(azro::Key::Space));
    CHECK(input.mouse().x == 0.0f);
    CHECK(input.mouse().y == 0.0f);
}

TEST_CASE("pressing a key marks it both pressed and down on that frame"){
    azro::Input input;
    input.begin_frame();

    input.key_event(azro::Key::Space, true);

    CHECK(input.down(azro::Key::Space));
    CHECK(input.pressed(azro::Key::Space));
    CHECK_FALSE(input.released(azro::Key::Space));
}

TEST_CASE("releasing a held key marks it released once and up on the next frame"){
    azro::Input input;
    input.begin_frame();
    input.key_event(azro::Key::Space, true);

    input.begin_frame();
    input.key_event(azro::Key::Space, false);

    CHECK(input.released(azro::Key::Space));
    CHECK_FALSE(input.down(azro::Key::Space));
    CHECK_FALSE(input.pressed(azro::Key::Space));

    input.begin_frame();
    CHECK_FALSE(input.released(azro::Key::Space));
}

TEST_CASE("tapping a key in one frame sets pressed and released without staying down"){
    azro::Input input;
    input.begin_frame();

    input.key_event(azro::Key::R, true);
    input.key_event(azro::Key::R, false);
    
    CHECK(input.released(azro::Key::R));
    CHECK(input.pressed(azro::Key::R));
    CHECK_FALSE(input.down(azro::Key::R));
}

TEST_CASE("mouse moving while button is held update position and keeps button down"){
    azro::Input input;
    input.begin_frame();
    input.mouse_button_event(azro::MouseButton::Left, true, 250, 50);

    input.mouse_move_event(20, 10);

    CHECK(input.down(azro::MouseButton::Left));
    CHECK(input.pressed(azro::MouseButton::Left));
    CHECK(input.mouse().x == 20.0f);
    CHECK(input.mouse().y == 10.0f);
}

TEST_CASE("mouse button is no longer pressed on the next frame"){
    azro::Input input;
    input.begin_frame();

    input.mouse_button_event(azro::MouseButton::Left, true, 250, 50);

    input.begin_frame();

    CHECK(input.down(azro::MouseButton::Left));
    CHECK_FALSE(input.pressed(azro::MouseButton::Left));
}

TEST_CASE("holding a key with OS key repeat counts as one press"){
    azro::Input input;
    input.begin_frame();
    input.key_event(azro::Key::Space, true);
    input.begin_frame();
    input.key_event(azro::Key::Space, true);      
    CHECK(input.down(azro::Key::Space));
    CHECK_FALSE(input.pressed(azro::Key::Space));
}

TEST_CASE("a click stores its position without any motion event"){
    azro::Input input;
    input.begin_frame();
    input.mouse_button_event(azro::MouseButton::Left, true, 250, 50);
    CHECK(input.pressed(azro::MouseButton::Left));
    CHECK_FALSE(input.pressed(azro::MouseButton::Right));
    CHECK(input.mouse().x == 250.0f);
    CHECK(input.mouse().y == 50.0f);
}

TEST_CASE("releasing the mouse button marks it released and not down"){
    azro::Input input;
    input.begin_frame();
    input.mouse_button_event(azro::MouseButton::Left, true, 250, 50);
    input.begin_frame();
    input.mouse_button_event(azro::MouseButton::Left, false, 250, 50);
    CHECK(input.released(azro::MouseButton::Left));
    CHECK_FALSE(input.down(azro::MouseButton::Left));
}
