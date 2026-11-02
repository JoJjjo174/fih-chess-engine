#include <algorithm>
#include <iostream>
#include "Game.h"
#include "MoveGenerator.h"

int main() {

    MoveGenerator move_generator;
    Game game = Game::parse_fen("8/2k5/8/3K4/8/1b6/8/8 w - - 0 1");

    std::vector<Move> moves = move_generator.generate_moves(game);

    for (Move move : moves) {
        std::cout << move.to_uci() << std::endl;
    }

}
