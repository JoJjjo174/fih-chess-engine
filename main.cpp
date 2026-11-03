#include <algorithm>
#include <cstring>
#include <iostream>
#include "Game.h"
#include "MoveGenerator.h"

int main() {

    MoveGenerator move_generator;
    Game game = Game::parse_fen("8/6K1/8/8/Q1pP1n1k/8/8/8 b - d3 0 1");

    std::vector<Move> moves = move_generator.generate_moves(game);

    for (Move move : moves) {
        std::cout << move.to_uci() << std::endl;
    }

}
