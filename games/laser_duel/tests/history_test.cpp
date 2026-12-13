#include "laser_duel/history.hpp"
#include <iostream>



int failure = 0;

void check(bool ok, const char* what){
    if(!ok){
        std::cerr<< "Fail: " << what<< "\n";
        ++failure;
    }
}

int main(){
    {
        laser_duel::Board b(3, 2);
        laser_duel::History history;

        laser_duel::Cell c = laser_duel::Cell::MirrorBackslash;
        history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos(2, 1), c), b);
        check(b.at({2, 1}) == laser_duel::Cell::MirrorBackslash, "cell = \\");
        check(history.can_undo(), "can undo the last cmd");
        check(!history.can_redo(), "can't redo the last cmd");
        check(history.undo(b), "undoing the last cmd");
        check(b.at({2, 1}) == laser_duel::Cell::Empty, "cell is Empty");
        check(history.can_redo(), "can redo");
        history.redo(b);
        check(b.at({2, 1}) == laser_duel::Cell::MirrorBackslash, "cell is \\");
    }

    {
        laser_duel::Board b(3, 2);
        laser_duel::History history;
        history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos(0, 0), laser_duel::Cell::MirrorSlash), b);
        history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos(0, 0), laser_duel::Cell::MirrorBackslash), b);
        history.undo(b);
        check(b.at({0, 0}) == laser_duel::Cell::MirrorSlash, "cell is /");
    }

    {
        laser_duel::Board b(3, 2);
        laser_duel::History history;
        history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos(0, 0), laser_duel::Cell::Wall), b);
        history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos(1, 0), laser_duel::Cell::Wall), b);
        history.undo(b);
        check(b.at({1,0}) == laser_duel::Cell::Empty, "undo restore empty");
        check(b.at({0,0}) == laser_duel::Cell::Wall, "cell (0,0) is still Wall");
        history.undo(b);
        check(!history.undo(b), "undo on empty history return false");
        check(b == laser_duel::Board(3,2), "b is fresh");
    }

    {
        laser_duel::Board b(3, 2);
        laser_duel::History history;
        history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos(0, 0), laser_duel::Cell::MirrorSlash), b);
        history.undo(b);
        history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos(1, 1), laser_duel::Cell::Wall), b);
        check(!history.can_redo(), "no cmd to redo");
        check(!history.redo(b), "no cmd to redo");
        check(b.at({1, 1}) == laser_duel::Cell::Wall, " only cell (1,1) is set to Wall");
    }

    {
        laser_duel::Board b(3, 2);
        laser_duel::History history;
        history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos{0,0}, laser_duel::Cell::Wall), b);
        history.execute(std::make_unique<laser_duel::SetCell>(laser_duel::GridPos{1,1}, laser_duel::Cell::MirrorBackslash), b);
        const laser_duel::Board edited = b;
        history.execute(std::make_unique<laser_duel::ResetBoard>(laser_duel::Board(3,2)), b);
        check(b == laser_duel::Board(3,2), "b is reseted");
        history.undo(b);
        check(b == edited, "back to previous b");
        history.undo(b);
        history.undo(b);
        check(b == laser_duel::Board(3,2), "two more undos give a fresh board");
    }


  

    
    return failure == 0 ? 0 : 1;
    
}
