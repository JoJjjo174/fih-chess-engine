#include <algorithm>
#include <chrono>
#include <cstring>
#include <filesystem>
#include <iostream>

#include "Engine.h"
#include "Game.h"
#include "MoveGenerator.h"

int main() {

    MoveGenerator move_generator;
    Game game = Game::parse_fen("3kn1q1/2p1p3/8/8/3N4/n7/1P6/3RK3 w - - 0 1");
    Engine engine(move_generator);

    std::cout << "Starting calculation..." << std::endl << std::endl;

    auto start = std::chrono::high_resolution_clock::now();

    Evaluation result = engine.minimax(game, 8, -999999, 999999, game.turn, true);

    auto stop = std::chrono::high_resolution_clock::now();

    auto duration =
        duration_cast<std::chrono::milliseconds>(
            stop - start);

    std::cout << "Move: " << result.moves.back().to_uci() << std::endl;
    std::cout << "Evaluation: " << result.eval << std::endl;
    std::cout << "Calculated in " << duration << std::endl;

    return 0;
}
