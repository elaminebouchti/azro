#include <iostream>
#include <stdexcept>
#include "laser_duel/board.hpp"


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

    check(b.cols() == 3 && b.rows() == 2, "board dimension 3x2");
    
    b.set({2, 1}, laser_duel::Cell::Wall);
    check(b.at({2, 1}) == laser_duel::Cell::Wall, "set and at  at (2, 1)");
    check(throws<std::out_of_range>([&] {(void)b.at({1, 2});}), "at({1, 2}) throws out_of_range");

    check(!b.in_bounds({-1, 0}), "(-1, 0) out of bounds");
    check(!b.in_bounds({3, 0}), "(3, 0) out of bounds");
    check(!b.in_bounds({0, 2}), "(0, 2) out of bounds");
    check(b.in_bounds({2, 1}), "(2, 1) is in bounds");

    auto parsed = laser_duel::Board::from_string("#./\n\\..\n");
    check(parsed.at({0, 0}) == laser_duel::Cell::Wall, "(0, 0) is Wall ");
    check(parsed.at({2, 0}) == laser_duel::Cell::MirrorSlash, "(2, 0) is a mirror slash");
    check(parsed.at({0, 1}) == laser_duel::Cell::MirrorBackslash, "(0, 1) is a mirror backslash");
    check(parsed.to_string() == "#./\n\\..\n", "the same input text");

    check(throws<std::invalid_argument>([&]{(void)parsed.from_string("..x\n");}), " x is an vaild argument");
    check(throws<std::invalid_argument>([&]{(void)parsed.from_string("...\n..\n");}), " x is an vaild argument");
    check(throws<std::invalid_argument>([&]{(void)parsed.from_string("");}), " empty board is an vaild argument");
    
    check(throws<std::invalid_argument>([&]{(void)laser_duel::Board(-1, 5);}), " Board(-1, 5) is an invalid argument");
    check(throws<std::invalid_argument>([&]{(void)laser_duel::Board(0, 0);}), " Board(0, 0) is an invalid argument");


    return failures == 0 ? 0 : 1;
}
