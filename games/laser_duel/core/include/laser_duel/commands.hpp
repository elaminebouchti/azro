#pragma once
#include "laser_duel/board.hpp"
#include <optional>


namespace laser_duel{
    class Command{
        public:
        virtual ~Command() = default;
        virtual void execute(laser_duel::Board& board) = 0;
        virtual void undo(laser_duel::Board& board) = 0;
    };

    class SetCell final : public Command{
        public:
        SetCell(laser_duel::GridPos pos, laser_duel::Cell after);
        void execute(laser_duel::Board& board) override;
        void undo(laser_duel::Board& board) override;
        private:
        laser_duel::GridPos pos_;
        laser_duel::Cell after_;
        laser_duel::Cell before_ = laser_duel::Cell::Empty;
    };

    class ResetBoard final : public Command{
        public:
        explicit ResetBoard(laser_duel::Board fresh);
        void execute(laser_duel::Board& board) override;
        void undo(laser_duel::Board& board) override;
        private:
        laser_duel::Board fresh_;
        std::optional<laser_duel::Board> before_;
    };
}
