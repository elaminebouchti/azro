#pragma once

#include "laser_duel/commands.hpp"
#include <memory>
#include <vector>
#include <cstddef>

namespace laser_duel{
    class History{
        public:
        void execute(std::unique_ptr<laser_duel::Command> cmd, laser_duel::Board& board);
        bool undo(laser_duel::Board& board);
        bool redo(laser_duel::Board& board);
        bool can_undo() const;
        bool can_redo() const;
        std::size_t undo_count() const;
        private:
        std::vector<std::unique_ptr<laser_duel::Command>> undo_;
        std::vector<std::unique_ptr<laser_duel::Command>> redo_;
    };
}
