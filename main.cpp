#include <algorithm>
#include <cstring>
#include <iostream>
#include "Game.h"
#include "MoveGenerator.h"

int main() {

    MoveGenerator move_generator;
    Game game = Game::parse_fen("6k1/5q2/1b6/8/3N1R2/5N2/8/5K2 w - - 0 1");

    std::vector<Move> moves = move_generator.generate_moves(game);

    for (Move move : moves) {
        std::cout << move.to_uci() << std::endl;
    }

}
