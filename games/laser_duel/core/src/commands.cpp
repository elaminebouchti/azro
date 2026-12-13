#include "laser_duel/commands.hpp"
#include <utility>


laser_duel::SetCell::SetCell(laser_duel::GridPos pos, laser_duel::Cell after): pos_(pos), after_(after){}

void laser_duel::SetCell::execute(laser_duel::Board& board){
    before_ = board.at(pos_);
    board.set(pos_, after_);
}

void laser_duel::SetCell::undo(laser_duel::Board& board){
    board.set(pos_, before_);
}

laser_duel::ResetBoard::ResetBoard(laser_duel::Board fresh): fresh_(std::move(fresh)){}

void laser_duel::ResetBoard::execute(laser_duel::Board& board){
    before_ = board;
    board = fresh_;
}

void laser_duel::ResetBoard::undo(laser_duel::Board& board){
    board = *before_;
}

