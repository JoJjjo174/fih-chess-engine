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

Evaluation Engine::minimax(Game game, int depth, int alpha, int beta, bool maximizing) {
    if (depth == 0) {
        return Evaluation(evaluate(game), {});
    }

    int best_eval_value = maximizing ? -999999 : 999999;
    Evaluation best_evaluation;

    std::vector<Move> moves = generator.generate_moves(game);

    for (Move move : moves) {
        Game new_game = game.clone();
        new_game.apply_move(move);
        Evaluation evaluation = minimax(new_game, depth-1, alpha, beta, !maximizing);

        if (maximizing) {
            if (evaluation.eval > best_eval_value) {
                best_eval_value = evaluation.eval;
                best_evaluation = evaluation;
                best_evaluation.moves.push_back(move);
            }
            alpha = std::max(alpha, evaluation.eval);
        }

        else {
            if (evaluation.eval < best_eval_value) {
                best_eval_value = evaluation.eval;
                best_evaluation = evaluation;
                best_evaluation.moves.push_back(move);
            }
            beta = std::min(beta, evaluation.eval);
        }

        if (beta <= alpha) {
            break;
        }
    }

    return best_evaluation;
}

Evaluation Engine::find_best_move(Game game, int max_depth) {
    return minimax(game, max_depth, -999999, 999999, game.turn);
}
