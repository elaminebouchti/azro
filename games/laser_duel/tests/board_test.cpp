#include "laser_duel/board.hpp"
#include <doctest/doctest.h>
#include <stdexcept>



TEST_CASE("new board is empty"){
    laser_duel::Board b(3, 2);

    CHECK(b.cols() == 3);
    CHECK(b.rows() == 2);

    for(int row = 0; row < 2; ++row){
        for(int col = 0; col < 3; ++col){
            CAPTURE(col);
            CAPTURE(row);
            CHECK(b.at({col, row}) == laser_duel::Cell::Empty);
        }
    }
}

TEST_CASE("set and at a Cell"){
    laser_duel::Board b(3, 2);
    b.set({2, 1}, laser_duel::Cell::Wall);

    CHECK(b.at({2, 1}) == laser_duel::Cell::Wall);
    CHECK(b.at({1, 1}) == laser_duel::Cell::Empty);
    CHECK(b.at({2, 0}) == laser_duel::Cell::Empty);
}

TEST_CASE("if a cell is out of bound: at throws"){
    laser_duel::Board b(3, 2);
    
    CHECK_THROWS_AS((void)b.at({2, 3}), std::out_of_range);
}

TEST_CASE("in_bounds returns true for valid coordinates and false outside"){
    laser_duel::Board b(3,2);

    CHECK(b.in_bounds({0, 0}));
    CHECK(b.in_bounds({2, 1}));
    CHECK_FALSE(b.in_bounds({-1, 0}));
    CHECK_FALSE(b.in_bounds({0, -1}));
    CHECK_FALSE(b.in_bounds({3, 0}));
}

TEST_CASE("from_string parses and to_string round-trip"){
    auto parsed = laser_duel::Board::from_string("#./\n\\..\n");
    auto text = parsed.to_string();
    REQUIRE(parsed.cols() == 3);
    REQUIRE(parsed.rows() == 2);
    CHECK(parsed.at({0, 0}) == laser_duel::Cell::Wall);
    CHECK(parsed.at({2, 0}) == laser_duel::Cell::MirrorSlash);
    CHECK(parsed.at({0, 1}) == laser_duel::Cell::MirrorBackslash);
    CHECK(text == "#./\n\\..\n");
}

TEST_CASE("from_string rejects unknown characters"){
    CHECK_THROWS_AS((void)laser_duel::Board::from_string("..x\n"), std::invalid_argument);
}
TEST_CASE("from_string rejects rows of different width"){
    CHECK_THROWS_AS((void)laser_duel::Board::from_string("...\n..\n"), std::invalid_argument);
}
TEST_CASE("from_string rejects text without any cells"){
    CHECK_THROWS_AS((void)laser_duel::Board::from_string(""), std::invalid_argument);
    CHECK_THROWS_AS((void)laser_duel::Board::from_string("\n\n\n\n"), std::invalid_argument);
}

TEST_CASE("from_string rejects rows of different width"){
    CHECK_THROWS_AS((void)laser_duel::Board::from_string("...\n..\n"), std::invalid_argument);
    CHECK_THROWS_AS((void)laser_duel::Board::from_string("..\n...\n"), std::invalid_argument);
}


TEST_CASE("number of rows and column must be > 0"){
    CHECK_THROWS_AS((void)laser_duel::Board(-1, 5), std::invalid_argument);
    CHECK_THROWS_AS((void)laser_duel::Board(0, 0), std::invalid_argument);
    CHECK_THROWS_AS((void)laser_duel::Board(-1, 1), std::invalid_argument);
}

TEST_CASE("cell_at maps pixel coordinates to cell indices"){
    laser_duel::Board b(3, 2);

    auto cell = laser_duel::cell_at(b, 250, 100, 100);
    REQUIRE(cell.has_value());
    CHECK(cell->col == 2);
    CHECK(cell->row == 1);
    
    cell = laser_duel::cell_at(b, 249.9f, 99.9f, 100);
    REQUIRE(cell.has_value());
    CHECK(cell->col == 2);
    CHECK(cell->row == 0);

    cell = laser_duel::cell_at(b, 299.9f, 199.9f, 100);
    REQUIRE(cell.has_value());
    CHECK(cell->col == 2);
    CHECK(cell->row == 1);

    cell = laser_duel::cell_at(b, 50, -30, 100);
    CHECK_FALSE(cell.has_value());
}

TEST_CASE("cell_at returns nullopt outside board bounds"){
    laser_duel::Board b(3, 2);
    CHECK(!laser_duel::cell_at(b, 300, 50, 100).has_value());
    CHECK(!laser_duel::cell_at(b, 50, 200, 100).has_value());
    CHECK(!laser_duel::cell_at(b, -0.5, 50, 100).has_value());
}

TEST_CASE("operator=="){
    laser_duel::Board a(3, 2);
    laser_duel::Board e(3, 2);
    CHECK(a == e);
}

TEST_CASE("boards with different cells are not equal"){
    laser_duel::Board a(3, 2);
    laser_duel::Board b(3, 2);
    a.set({1,1}, laser_duel::Cell::Wall);

    CHECK_FALSE(a == b);
}

TEST_CASE("next_on_click cycles Empty -> MirrorSlash -> MirrorBackslash"){

    CHECK(laser_duel::next_on_click(laser_duel::Cell::Empty) == laser_duel::Cell::MirrorSlash);
    CHECK(laser_duel::next_on_click(laser_duel::Cell::MirrorSlash) == laser_duel::Cell::MirrorBackslash);
    CHECK(laser_duel::next_on_click(laser_duel::Cell::MirrorBackslash) == laser_duel::Cell::Empty);
}

TEST_CASE("next_on_click keeps Wall unchanged"){
    CHECK(laser_duel::next_on_click(laser_duel::Cell::Wall) == laser_duel::Cell::Wall);
}
