#include <algorithm>
#include <iostream>
#include "Game.h"
#include "MoveGenerator.h"

int main() {

    MoveGenerator move_generator;
    Game game = Game::parse_fen("8/2k5/8/4q3/8/3R1n2/8/4K3 w - - 0 1");

    std::vector<Move> moves = move_generator.generate_moves(game);

    for (Move move : moves) {
        std::cout << move.to_uci() << std::endl;
    }

}
