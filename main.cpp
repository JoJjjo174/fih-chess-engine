#include <algorithm>
#include <chrono>
#include <cstring>
#include <iostream>

#include "Engine.h"
#include "Game.h"
#include "MoveGenerator.h"

int main() {

    MoveGenerator move_generator;
    Game game = Game::parse_fen("3kn1q1/2p1p3/8/8/3N4/n7/1P6/3RK3 w - - 0 1");
    Engine engine(move_generator);

    auto start = std::chrono::high_resolution_clock::now();

    Evaluation result = engine.find_best_move(game, 9);

    std::cout << result.eval << std::endl;
    std::cout << result.moves[result.moves.size()-1].to_uci() << std::endl;

    auto stop = std::chrono::high_resolution_clock::now();

    auto duration =
        duration_cast<std::chrono::milliseconds>(
            stop - start);

    std::cout << duration << std::endl;

}
