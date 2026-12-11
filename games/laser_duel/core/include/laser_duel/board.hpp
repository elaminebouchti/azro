#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <optional>


namespace laser_duel{

    enum class Cell : std::uint8_t {Empty, Wall, MirrorSlash, MirrorBackslash};

    struct GridPos{
        int col;
        int row;
        friend bool operator==(GridPos, GridPos) = default;
    };

    class Board{
        public:
        Board(int cols, int rows);
        friend bool operator==(const Board&, const Board&) = default;

        static Board from_string(std::string_view text);
        std::string to_string() const;
        int cols() const;
        int rows() const;
        bool in_bounds(GridPos p) const;
        Cell at(GridPos p) const;
        void set(GridPos p, Cell c);
        Cell next_on_click(Cell c);

        private:
        std::size_t index(GridPos p) const;
        int cols_;
        int rows_;
        std::vector<Cell> cells_;
    };

    std::optional<GridPos> cell_at(const Board& board, float x, float y, float cell_size);
}

