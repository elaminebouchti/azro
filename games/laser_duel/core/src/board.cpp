#include "laser_duel/board.hpp"
#include <stdexcept>
#include <format>
#include <cmath>

namespace{
    int check(int n, const char* what){
        if(n <= 0) throw std::invalid_argument(what + std::string(" <= 0 \n"));
        else return n;
    }
}

laser_duel::Board::Board(int cols, int rows): cols_(check(cols, "columns")), rows_(check(rows, "rows")), cells_(cols_ * rows_){
    for(int row = 0; row < rows_; ++row){
        for(int col = 0; col < cols_; ++col){
            cells_[col * rows_ + row] = Cell::Empty;
        }
    }
}

laser_duel::Board laser_duel::Board::from_string(std::string_view text){
    std::size_t start = 0;
    std::size_t length = 0;
    bool width_known = false;
    std::string_view line;
    int height = 0;
    while(start < text.size()){
        size_t end = text.find('\n', start);
        if(end == text.npos) end = text.size();
        if(end == start ){
            start = end + 1;
            continue;
        }

        if(!width_known){
            length = end - start;
            width_known = true;
        }

        if(length != end - start) throw std::invalid_argument(std::format("Board: row {} has {} cells, expected {}", height, end - start, length));
        start = end + 1;
        height++;
    }
    if(height == 0) throw std::invalid_argument("Board: empty board");
    int width = static_cast<int>(length);

    Board board(width, height);
    bool correct_char = false;

    start = 0;
    int row = 0;
    while(start < text.size()){
        size_t end = text.find('\n', start);
        if(end == text.npos) end = text.size();
        if(end == start){
            start = end + 1;
            continue;}
        line = text.substr(start, length);
        start = end + 1;
        for(int cols = 0; cols < width; ++cols){
            switch(line[cols]){
                case '#':
                    board.cells_[row * width + cols] = Cell::Wall;
                    correct_char = true;
                    break;
                case '.':
                    board.cells_[row * width + cols] = Cell::Empty;
                    correct_char = true;
                    break;
                case '/':
                    board.cells_[row * width + cols] = Cell::MirrorSlash;
                    correct_char = true;
                    break;
                case '\\':
                    board.cells_[row * width + cols] = Cell::MirrorBackslash;
                    correct_char = true;
                    break;
            }
            if(!correct_char) throw std::invalid_argument(std::format("Board: unknown cell '{}' at row {}, col {}", line[cols], row, cols));
            correct_char = false;
        }
        row++;
    }
    return board;
}

std::string laser_duel::Board::to_string() const{
    std::string text;
    for(int row = 0; row < rows_; ++row){
        for(int col = 0; col < cols_; ++col){
            switch(cells_[row * cols_ + col]){
                case Cell::Empty:
                    text.push_back('.');
                    break;
                case Cell::Wall:
                    text.push_back('#');
                    break;
                case Cell::MirrorSlash:
                    text.push_back('/');
                    break;
                case Cell::MirrorBackslash:
                    text.push_back('\\');
                    break;
            }
        }
        text.push_back('\n');
    }
    return text;
}

int laser_duel::Board::cols() const{
    return cols_;
}

int laser_duel::Board::rows() const{
    return rows_;
}

bool laser_duel::Board::in_bounds(GridPos p) const{
    if(0 <= p.col && p.col < cols_ && 0 <= p.row && p.row < rows_) return true;
    else return false;
}

size_t laser_duel::Board::index(GridPos p) const{
    if(!in_bounds(p)) throw std::out_of_range(std::format("Board: position ({}, {}) is out of the board", p.row, p.col));
    else return p.row * cols_ + p.col;
}

laser_duel::Cell laser_duel::Board::at(GridPos p) const{
    return cells_[index(p)];
}

void laser_duel::Board::set(GridPos p, Cell c){
    cells_[index(p)] = c;
}

std::optional<laser_duel::GridPos> laser_duel::cell_at(const laser_duel::Board& board, float x, float y, float cell_size){
    int col = static_cast<int>(std::floor(x / cell_size));
    int row = static_cast<int>(std::floor(y / cell_size));
    if(!board.in_bounds({col, row})) return std::nullopt;
    return GridPos{col, row};
}


laser_duel::Cell next_on_click(laser_duel::Cell cell){
    switch(cell){
        case laser_duel::Cell::Wall:
            break;
        case laser_duel::Cell::Empty:
            cell = laser_duel::Cell::MirrorSlash;
            break;
        case laser_duel::Cell::MirrorSlash:
            cell = laser_duel::Cell::MirrorBackslash;
            break;
        case laser_duel::Cell::MirrorBackslash:
            cell = laser_duel::Cell::Empty;
            break;
    }
    return cell;
}
