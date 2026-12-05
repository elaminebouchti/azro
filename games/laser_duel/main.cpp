#include "laser_duel/board.hpp"
#include "azro/window.hpp"
#include "azro/renderer.hpp"
#include "azro/platform.hpp"




constexpr const char* Level = "........\n.#....\\.\n........\n...##...\n...##...\n........\n./....#.\n........";

namespace{
    azro::Color Light = {235, 235 , 210};
    azro::Color Dark = {200, 200, 100};
    float Cell = 100.0f;
    void draw_board(azro::Renderer& renderer, const laser_duel::Board& board){
        for (int row = 0; row < board.rows(); ++row) {
            for (int col = 0; col < board.cols(); ++col) {
                const azro::Color c = (row + col) % 2 == 0 ? Light : Dark;
                renderer.draw_rect(static_cast<float>(col) * Cell,
                                    static_cast<float>(row) * Cell,
                                    Cell, Cell, c);
            }
        }
        float cx = 0.0f, cy = 0.0f;

        for(int row = 0; row < board.rows(); ++row){
            for(int col = 0; col < board.cols(); ++col){
                cx = static_cast<float>(col) * Cell + Cell / 2;
                cy = static_cast<float>(row) * Cell + Cell / 2;
                switch(board.at({col, row})){
                    case laser_duel::Cell::Empty:
                        break;
                    case laser_duel::Cell::Wall:
                        renderer.draw_rect(cx - 40.0f, cy - 40.0f, Cell - 20.0f, Cell - 20.0f, {90, 90, 100});
                        break;
                    case laser_duel::Cell::MirrorSlash:
                        renderer.draw_rect(cx - 5.0f, cy - 60.0f, 10.0f, 120.0f, {80, 200, 255}, 3.14f / 4.0f);
                        break;
                    case laser_duel::Cell::MirrorBackslash:
                        renderer.draw_rect(cx - 5.0f, cy - 60.0f, 10.0f, 120.0f, {80, 200, 255}, - 3.14f / 4.0f);
                        break;
                }
            }
        }
    }
}

int main(){
    laser_duel::Board board = laser_duel::Board::from_string(Level);
    azro::Platform platform;
    azro::Window window("azro, window", board.cols() * 100, board.rows() * 100);
    azro::Renderer renderer(board.cols() * 100, board.rows() * 100);

    while(!window.should_close()){
        window.poll_events();
        window.clear(250, 250, 250);
        draw_board(renderer, board);
        renderer.flush();
        window.present();
    }


    return 0;
}
