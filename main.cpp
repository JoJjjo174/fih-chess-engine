#include <algorithm>
#include <chrono>
#include <cstring>
#include <iostream>

#include "Engine.h"
#include "Game.h"
#include "MoveGenerator.h"

int main() {

    MoveGenerator move_generator;
    Game game;
    Engine engine(move_generator);

    auto start = std::chrono::high_resolution_clock::now();

    std::cout << engine.find_best_move(game, 9) << std::endl;

    auto stop = std::chrono::high_resolution_clock::now();

    auto duration =
        duration_cast<std::chrono::milliseconds>(
            stop - start);

    std::cout << duration << std::endl;

}
