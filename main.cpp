#include <iostream>
#include "Game.h"
#include "MoveGenerator.h"

int main() {

    MoveGenerator move_generator;
    Game game = Game::parse_fen("8/8/2k5/8/5Pp1/8/8/4K3 b - f3 0 1");

    std::vector<Move> moves = move_generator.generate_moves(game);

    Move makeMove(30, 21, PAWN, -1);
    game.apply_move(makeMove);

    std::cout << game.black << std::endl;
    std::cout << game.pawns << std::endl;

}
