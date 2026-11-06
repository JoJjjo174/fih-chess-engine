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

    std::vector<Evaluation> results = engine.find_best_move(game, 8);

    auto stop = std::chrono::high_resolution_clock::now();

    auto duration =
        duration_cast<std::chrono::milliseconds>(
            stop - start);

    std::cout << "Move: " << results[0].moves.back().to_uci() << std::endl;
    std::cout << "Evaluation: " << results[0].eval << std::endl;
    std::cout << "Calculated in " << duration << std::endl;

    for (Move move : results[0].moves) {
        std::cout << move.to_uci() << std::endl;
    }

    return 0;
}
