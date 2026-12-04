#include "laser_duel/board.hpp"
#include <stdexcept>
#include <format>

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
    std::size_t length = text.find('\n', start) - start;
    if(length == 0) throw std::invalid_argument("Board: empty board");
    std::string_view line;
    int width = length;
    int height = 0;
    while(start < text.size()){
        start += length + 1;
        size_t new_line_length = text.find('\n', start) - start;
        if(length != new_line_length)  throw std::invalid_argument(std::format("Board : row {} has {} Cells, expected {} ", height, new_line_length, length));
        height++;
    }

    Board board(width, height);
    bool correct_char = false;

    start = 0;
    int row = 0;
    while(start < text.size()){
        line = text.substr(start, length);
        start += length + 1;
        for(int cols = 0; cols < length; ++cols){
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
                    board.cells_[row * width + cols] = Cell::MirrorBlackslash;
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
                case Cell::MirrorBlackslash:
                    text.push_back('\\');
                    break;
            }
        }
        text.push_back('\n');
    }
    return text;
}
