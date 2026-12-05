#include "laser_duel/board.hpp"
#include <azro/window.hpp>
#include <azro/renderer.hpp>
#include <azro/platform.hpp>
#include <azro/frame_timer.hpp>
#include <numbers>
#include <iostream>



constexpr const char* Level = R"(
........
.#....\.
........
...##...
...##...
........
./....#.
........
)";

namespace{
    constexpr azro::Color Light = {235, 235 , 210};
    constexpr azro::Color Dark = {200, 200, 180};
    constexpr float inset = 10.0f;
    constexpr float CellSize = 100.0f;
    void draw_board(azro::Renderer& renderer, const laser_duel::Board& board){
        for (int row = 0; row < board.rows(); ++row) {
            for (int col = 0; col < board.cols(); ++col) {
                const azro::Color c = (row + col) % 2 == 0 ? Light : Dark;
                renderer.draw_rect(static_cast<float>(col) * CellSize,
                                    static_cast<float>(row) * CellSize,
                                    CellSize, CellSize, c);
            }
        }
        float cx = 0.0f, cy = 0.0f;

        for(int row = 0; row < board.rows(); ++row){
            for(int col = 0; col < board.cols(); ++col){
                cx = static_cast<float>(col) * CellSize + CellSize / 2;
                cy = static_cast<float>(row) * CellSize + CellSize / 2;
                switch(board.at({col, row})){
                    case laser_duel::Cell::Empty:
                        break;
                    case laser_duel::Cell::Wall:
                        renderer.draw_rect(static_cast<float>(col) * CellSize + inset, static_cast<float>(row) * CellSize + inset, CellSize - 2 * inset, CellSize - 2 * inset, {90, 90, 100});
                        break;
                    case laser_duel::Cell::MirrorSlash:
                        renderer.draw_rect(cx - 5.0f, cy - 60.0f, 10.0f, 120.0f, {80, 200, 255}, std::numbers::pi_v<float> / 4.0f);
                        break;
                    case laser_duel::Cell::MirrorBackslash:
                        renderer.draw_rect(cx - 5.0f, cy - 60.0f, 10.0f, 120.0f, {80, 200, 255}, -std::numbers::pi_v<float> / 4.0f);
                        break;
                }
            }
        }
    }
}

int main(){
        try{
        laser_duel::Board board = laser_duel::Board::from_string(Level);
        azro::Platform platform;
        azro::Window window("Laser Duel", board.cols() * static_cast<int>(CellSize), board.rows() * static_cast<int>(CellSize));
        azro::Renderer renderer(board.cols() * static_cast<int>(CellSize), board.rows() * static_cast<int>(CellSize));
        azro::FrameTimer timer(60);
        while(!window.should_close()){
            timer.tick();
            window.poll_events();
            window.clear(250, 250, 250);
            draw_board(renderer, board);
            renderer.flush();
            window.present();
            }
    } catch (const std::exception& e){
        std::cerr << e.what() << "\n";
        return 1;
    }

    return 0;
}
