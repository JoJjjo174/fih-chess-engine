#include <algorithm>
#include <iostream>
#include "Game.h"
#include "MoveGenerator.h"

int main() {

    MoveGenerator move_generator;
    Game game = Game::parse_fen("8/2k2B2/8/4r3/8/2N5/8/4K3 w - - 0 1");

    std::vector<Move> moves = move_generator.generate_moves(game);

    for (Move move : moves) {
        std::cout << move.to_uci() << std::endl;
    }

}
