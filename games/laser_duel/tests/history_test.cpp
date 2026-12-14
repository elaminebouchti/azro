#include "laser_duel/history.hpp"
#include <doctest/doctest.h>

TEST_CASE("one executed SetCell"){
    laser_duel::Board b(3, 2);
    laser_duel::History history;
    history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos{2, 1}, laser_duel::Cell::MirrorBackslash), b);
    
    SUBCASE("undo clears the cell"){
        CHECK(history.undo(b));
        CHECK(b.at({2, 1}) == laser_duel::Cell::Empty);
    }

    SUBCASE("redo after undo sets it again"){
        history.undo(b);
        CHECK(history.redo(b));
        CHECK(b.at({2, 1}) == laser_duel::Cell::MirrorBackslash);
    }
}

TEST_CASE("undo restores the previous value, not Empty"){
    laser_duel::Board b(3, 2);
    laser_duel::History history;

    history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos{0, 0}, laser_duel::Cell::MirrorSlash), b);
    history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos{0, 0}, laser_duel::Cell::MirrorBackslash), b);
    history.undo(b);        
    
    CHECK(b.at({0, 0}) == laser_duel::Cell::MirrorSlash);
}

TEST_CASE("undo return false on empty history and only return the previous value, not empty"){
    laser_duel::Board b(3, 2);
    laser_duel::History history;
    
    history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos{0, 0}, laser_duel::Cell::Wall), b);
    history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos{1, 0}, laser_duel::Cell::Wall), b);

    history.undo(b);

    CHECK(b.at({1,0}) == laser_duel::Cell::Empty);
    CHECK(b.at({0,0}) == laser_duel::Cell::Wall);
    
    history.undo(b);
    
    CHECK_FALSE(history.undo(b));
    CHECK(b == laser_duel::Board(3, 2));
}

TEST_CASE("a new command clears redo"){
    laser_duel::Board b(3, 2);
    laser_duel::History history;

    history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos{0, 0}, laser_duel::Cell::MirrorSlash), b);
    history.undo(b);
    history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos{1, 1}, laser_duel::Cell::Wall), b);

    CHECK_FALSE(history.can_redo());
    CHECK_FALSE(history.redo(b));
    CHECK(b.at({1, 1}) == laser_duel::Cell::Wall);
}

TEST_CASE("ResetBoard can be undone, and the plcaements before it too"){
    laser_duel::Board b(3, 2);
    laser_duel::History history;

    history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos{0,0}, laser_duel::Cell::Wall), b);
    history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos{1,1}, laser_duel::Cell::MirrorBackslash), b);    

    const laser_duel::Board edited = b;
    history.execute(std::make_unique<laser_duel::ResetBoard>(laser_duel::Board(3, 2)), b);

    CHECK(b == laser_duel::Board(3, 2));

    history.undo(b);
    CHECK(b == edited);

    history.undo(b);
    history.undo(b);
    CHECK(b == laser_duel::Board(3, 2));
}
