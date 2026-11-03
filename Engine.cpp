//
// Created by jonathan on 11/3/26.
//

#include "Engine.h"

#include <vector>

Engine::Engine(MoveGenerator generator) {
    this->generator = generator;
}

int Engine::evaluate(Game game) {
    int white =
        std::popcount(game.pawns & game.white) * 100 +
        std::popcount(game.knights & game.white) * 300 +
        std::popcount(game.bishops & game.white) * 300 +
        std::popcount(game.rooks & game.white) * 500 +
        std::popcount(game.queens & game.white) * 900;

    int black =
        std::popcount(game.pawns & game.black) * 100 +
        std::popcount(game.knights & game.black) * 300 +
        std::popcount(game.bishops & game.black) * 300 +
        std::popcount(game.rooks & game.black) * 500 +
        std::popcount(game.queens & game.black) * 900;

    return white - black;
}

int Engine::minimax(Game game, int depth, int alpha, int beta, bool maximizing) {
    if (depth == 0) {
        return evaluate(game);
    }

    int best_eval = maximizing ? -999999 : 999999;

    std::vector<Move> moves = generator.generate_moves(game);

    for (Move move : moves) {
        Game new_game = game.clone();
        new_game.apply_move(move);
        int evaluation = minimax(new_game, depth-1, alpha, beta, !maximizing);

        if (maximizing) {
            best_eval = std::max(best_eval, evaluation);
            alpha = std::max(alpha, evaluation);
        }

        else {
            best_eval = std::min(best_eval, evaluation);
            beta = std::min(beta, evaluation);
        }

        if (beta <= alpha) {
            break;
        }
    }

    return best_eval;
}

int Engine::find_best_move(Game game, int max_depth) {
    return minimax(game, max_depth, -999999, 999999, game.turn);
}
