#include <iostream>
#include <stdexcept>
#include "laser_duel/board.hpp"
#include <format>


int failures = 0;
void check(bool ok, const char* what){
    if(!ok){
        std::cerr << "FAIL : " << what << "\n";
        ++failures;
    }
}

template <typename E, typename F> bool throws(F f){
    try{
        f();
        return false;
    }
    catch(const E&){
        return true;}
    catch(const std::exception& e){
        std::cerr << "unexepected exeception: " << e.what() << "\n";
        return false;
    }
}

int main(){
    laser_duel::Board b(3, 2);
    
    for(int row = 0; row < 2; ++row){
        for(int col = 0; col < 3; ++col){
            check(b.at({col, row}) == laser_duel::Cell::Empty, std::format("cell ({}, {}) is empty", row, col).c_str());
        }
    }

    check(b.cols() == 3 && b.rows() == 2, "board dimension 3x2");
    
    b.set({2, 1}, laser_duel::Cell::Wall);
    check(b.at({2, 1}) == laser_duel::Cell::Wall, "set and at  at (2, 1)");
    check(b.at({1, 1}) == laser_duel::Cell::Empty, "cell (1,1) is empty");
    check(b.at({2, 0}) == laser_duel::Cell::Empty, "cell (2,0) is empty");
    check(throws<std::out_of_range>([&] {(void)b.at({1, 2});}), "at({1, 2}) throws out_of_range");

    check(!b.in_bounds({-1, 0}), "(-1, 0) out of bounds");
    check(!b.in_bounds({3, 0}), "(3, 0) out of bounds");
    check(!b.in_bounds({0, 2}), "(0, 2) out of bounds");
    check(b.in_bounds({2, 1}), "(2, 1) is in bounds");

    auto parsed = laser_duel::Board::from_string("#./\n\\..\n");
    check(parsed.cols() == 3 && parsed.rows() == 2, "parsed columns 3 , rows 2");
    check(parsed.at({0, 0}) == laser_duel::Cell::Wall, "(0, 0) is Wall ");
    check(parsed.at({2, 0}) == laser_duel::Cell::MirrorSlash, "(2, 0) is a mirror slash");
    check(parsed.at({0, 1}) == laser_duel::Cell::MirrorBackslash, "(0, 1) is a mirror backslash");
    check(parsed.to_string() == "#./\n\\..\n", "the same input text");

    check(throws<std::invalid_argument>([&]{(void)parsed.from_string("..x\n");}), " x is an vaild argument");
    check(throws<std::invalid_argument>([&]{(void)parsed.from_string("...\n..\n");}), " x is an vaild argument");
    check(throws<std::invalid_argument>([&]{(void)parsed.from_string("");}), " empty board is an vaild argument");
    check(throws<std::invalid_argument>([&]{(void)parsed.from_string("\n\n\n\n");}), " empty board is an vaild argument");
    
    check(throws<std::invalid_argument>([&]{(void)laser_duel::Board(-1, 5);}), " Board(-1, 5) is an invalid argument");
    check(throws<std::invalid_argument>([&]{(void)laser_duel::Board(0, 0);}), " Board(0, 0) is an invalid argument");

    laser_duel::Board c(3, 2);
    std::optional<laser_duel::GridPos> cell = laser_duel::cell_at(c, 0, 0, 100);
    check(cell.value().col == 0 && cell.value().row == 0 , "Cell {0, 0}");
    cell = laser_duel::cell_at(c, 250, 150, 100);
    check(cell.value().col == 2 && cell.value().row == 1 , "Cell {2, 1}");
    cell = laser_duel::cell_at(c, 299.9f, 199.9f, 100);
    check(cell.value().col == 2 && cell.value().row == 1 , "Cell {2, 1}");
    cell = laser_duel::cell_at(c, 300, 50, 100);
    check(!cell.has_value(), "outside");
    cell = laser_duel::cell_at(c, 50, 200, 100);
    check(!cell.has_value(), "outside");
    cell = laser_duel::cell_at(c, -0.5, 50, 100);
    check(!cell.has_value(), "outside");
    cell = laser_duel::cell_at(c, 50, -30, 100);
    check(!cell.has_value(), "outside");

    {
        laser_duel::Board a(3,2);
        laser_duel::Board e(3,2);
        check(a == e, "two fresh board are equal");
        e.set({1,1}, laser_duel::Cell::Wall);
        check(!(e == laser_duel::Board(3, 2)), " a board with one cell is not fresh");
        check(laser_duel::next_on_click(a.at({1, 1})) == laser_duel::Cell::MirrorSlash, "next on empty Cell /");
        a.set({1,1}, laser_duel::Cell::MirrorSlash);
        check(laser_duel::next_on_click(a.at({1, 1})) == laser_duel::Cell::MirrorBackslash, "next of / is \\");
        a.set({1, 1}, laser_duel::Cell::MirrorBackslash);
        check(laser_duel::next_on_click(a.at({1,1})) == laser_duel::Cell::Empty, "next of \\ is empty cell");
        a.set({1,1}, laser_duel::Cell::Wall);
        check(laser_duel::next_on_click(a.at({1,1})) == laser_duel::Cell::Wall, "next of Wall is Wall");
    }



    return failures == 0 ? 0 : 1;
}
