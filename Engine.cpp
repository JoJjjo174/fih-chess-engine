//
// Created by jonathan on 11/3/26.
//

#include "Engine.h"

#include <algorithm>
#include <atomic>
#include <future>
#include <iostream>
#include <thread>
#include <vector>

Engine::Engine(MoveGenerator& generator) : generator(generator) {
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

Evaluation Engine::minimax(Game game, int depth, int alpha, int beta, bool maximizing, std::atomic<bool>& interrupt) {
    if (depth == 0 || interrupt) {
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
        Evaluation evaluation = minimax(new_game, depth-1, alpha, beta, !maximizing, interrupt);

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

Evaluation Engine::find_best_move(Game game, int depth, std::atomic<bool>& interrupt, int time_limit) {
    int alpha = -999999;
    int beta = 999999;
    bool maximizing = game.turn;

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

    std::future<Evaluation> minimax_results[moves.size()];
    for (int i = 0; i < moves.size(); i++) {
        Move move = moves[i];
        Game new_game = game.clone();
        new_game.apply_move(move);
        minimax_results[i] = std::async(
            std::launch::async,
            &Engine::minimax,
            this,
            std::ref(new_game),
            depth-1,
            alpha,
            beta,
            !maximizing,
            std::ref(interrupt)
        );
    }

    if (time_limit != -1) {
        std::this_thread::sleep_for(std::chrono::milliseconds(time_limit));
        interrupt = true;
    }

    Evaluation best_evaluation = Evaluation(maximizing ? -999999 : 999999, {});
    for (int i = 0; i < moves.size(); i++) {
        Evaluation evaluation = minimax_results[i].get();
        Move move = moves[i];

        if (maximizing) {
            if (evaluation.eval > best_evaluation.eval) {
                best_evaluation = evaluation;
                best_evaluation.moves.push_back(move);
            }
        }

        else {
            if (evaluation.eval < best_evaluation.eval) {
                best_evaluation = evaluation;
                best_evaluation.moves.push_back(move);
            }
        }
    }

    std::reverse(best_evaluation.moves.begin(), best_evaluation.moves.end());
    std::cout << "bestmove " << best_evaluation.moves[0].to_uci() << " ponder " << best_evaluation.moves[1].to_uci() << std::endl;
    std::cout << best_evaluation.moves.size() << std::endl;

    return best_evaluation;
}
