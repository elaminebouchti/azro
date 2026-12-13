#include "laser_duel/history.hpp"


void laser_duel::History::execute(std::unique_ptr<laser_duel::Command> cmd, laser_duel::Board& board){
    cmd->execute(board);
    undo_.push_back(std::move(cmd));
    redo_.clear();
}

bool laser_duel::History::undo(laser_duel::Board& board){
    if(undo_.empty()) return false;
    auto cmd = std::move(undo_.back());
    undo_.pop_back();
    cmd->undo(board);
    redo_.push_back(std::move(cmd));
    return true;  
}

bool laser_duel::History::redo(laser_duel::Board& board){
    if(redo_.empty()) return false;
    auto cmd = std::move(redo_.back());
    redo_.pop_back();
    cmd->execute(board);
    undo_.push_back(std::move(cmd));
    return true;
}

bool laser_duel::History::can_redo() const{
    if(redo_.empty()) return false;
    return true;
}

bool laser_duel::History::can_undo() const{
    if(undo_.empty()) return false;
    return true;
}

std::size_t laser_duel::History::undo_count() const{
    return undo_.size();

}
