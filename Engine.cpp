//
// Created by jonathan on 11/3/26.
//

#include "Engine.h"

#include <algorithm>
#include <iostream>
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
    std::vector<Move> moves = generator.generate_moves(game);
    if (game.game_state == DRAW) {
        return Evaluation(0, {});
    }
    if (game.game_state == CHECKMATE) {
        return Evaluation(game.turn ? -100000-depth : 100000+depth, {});
    }

    Evaluation best_evaluation = Evaluation(maximizing ? -999999 : 999999, {});

    for (Move move : moves) {
        Game new_game = game.clone();
        new_game.apply_move(move);
        Evaluation evaluation = minimax(new_game, depth-1, alpha, beta, !maximizing);

        if (maximizing) {
            if (evaluation.eval > best_evaluation.eval) {
                best_evaluation = evaluation;
                best_evaluation.moves.push_back(move);
            }
            alpha = std::max(alpha, evaluation.eval);
        }

        else {
            if (evaluation.eval < best_evaluation.eval) {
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

std::vector<Evaluation> Engine::find_best_move(Game game, int max_depth) {
    int alpha = -999999;
    int beta = 999999;

    std::vector<Evaluation> evaluated_moves = {};

    if (max_depth == 0) {
        return {Evaluation(evaluate(game), {})};
    }
    std::vector<Move> moves = generator.generate_moves(game);
    if (game.game_state == DRAW) {
        return {Evaluation(0, {})};
    }
    if (game.game_state == CHECKMATE) {
        return {Evaluation(game.turn ? -100000-max_depth : 100000+max_depth, {})};
    }

    for (Move move : moves) {
        Game new_game = game;
        new_game.apply_move(move);
        Evaluation evaluation = minimax(new_game, max_depth-1, alpha, beta, !game.turn);

        if (game.turn) {
            alpha = std::max(alpha, evaluation.eval);
        }

        else {
            beta = std::min(beta, evaluation.eval);
        }

        evaluation.moves.push_back(move);
        evaluated_moves.push_back(evaluation);

        if (beta <= alpha) {
            break;
        }
    }

    std::sort(evaluated_moves.begin(), evaluated_moves.end(), [](const Evaluation& a, const Evaluation&b) {
       return a.eval > b.eval;
    });
    return evaluated_moves;
}
