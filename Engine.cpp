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
    if (transposition_table.empty()) {
        transposition_table.resize(33554432);
    }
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

void Engine::sort_moves(std::vector<Move> &moves, Move predicted_best_move) {
    if (predicted_best_move.from < 64) {
        for (Move& move : moves) {
            if (move.equals(predicted_best_move)) {
                move.score += 4000;
                break;
            }
        }
    }

    std::ranges::sort(moves, [] (const Move& move1, const Move& move2) {
       return move2.score < move1.score;
    });
}

int Engine::minimax(Game game, int depth, int alpha, int beta, bool maximizing, std::atomic<bool> &interrupt) {
    uint64_t hash = game.get_zobrist_hash();
    TranspositionEntry entry;
    {
        std::lock_guard<std::mutex> lock(transposition_mutex);
        entry = transposition_table[hash & ((1<<25)-1)];
    }

    Move predicted_best_move = Move(64,64,EMPTY,-1);

    if (entry.hash == hash && entry.depth >= depth) {
        predicted_best_move = entry.best_move;
        if (entry.flag == EXACT) {
            return entry.evaluation;
        }
        if (entry.flag == LOWERBOUND && entry.evaluation >= beta) {
            return entry.evaluation;
        }
        if (entry.flag == UPPERBOUND && entry.evaluation <= alpha) {
            return entry.evaluation;
        }
    }

    if (interrupt) {
        return 0;
    }
    if (depth == 0) {
        return evaluate(game);
    }
    std::vector<Move> moves = generator.generate_moves(game);
    if (game.game_state == DRAW) {
        return 0;
    }
    if (game.game_state == CHECKMATE) {
        return game.turn ? -100000-depth : 100000+depth;
    }

    int original_alpha = alpha;
    int original_beta = beta;
    int best_evaluation = maximizing ? -999999 : 999999;
    Move best_move(64,64,EMPTY,-1);
    sort_moves(moves, predicted_best_move);

    for (Move move : moves) {
        Game new_game = game.clone();
        new_game.apply_move(move);
        int evaluation = minimax(new_game, depth-1, alpha, beta, !maximizing, interrupt);

        if (maximizing) {
            if (evaluation > best_evaluation) {
                best_evaluation = evaluation;
                best_move = move;
            }
            alpha = std::max(alpha, evaluation);
        }

        else {
            if (evaluation < best_evaluation) {
                best_evaluation = evaluation;
                best_move = move;
            }
            beta = std::min(beta, evaluation);
        }

        if (interrupt) {
            return 0;
        }

        if (beta <= alpha) {
            break;
        }
    }

    TTFlag flag;
    if (best_evaluation <= original_alpha) {
        flag = UPPERBOUND;
    } else if (best_evaluation >= original_beta) {
        flag = LOWERBOUND;
    } else {
        flag = EXACT;
    }
    entry.hash = hash;
    entry.evaluation = best_evaluation;
    entry.depth = depth;
    entry.best_move = best_move;
    entry.flag = flag;
    {
        std::lock_guard<std::mutex> lock(transposition_mutex);
        transposition_table[hash & ((1<<25)-1)] = entry;
    }

    return best_evaluation;
}

void Engine::find_best_move(Game game, int depth, std::atomic<bool>& interrupt, int time_limit) {
    int alpha = -999999;
    int beta = 999999;
    bool maximizing = game.turn;

    if (depth == 0) {
        return;
    }
    std::vector<Move> moves = generator.generate_moves(game);
    if (game.game_state == DRAW || game.game_state == CHECKMATE) {
        return;
    }

    std::future<int> minimax_results[moves.size()];
    for (int i = 0; i < moves.size(); i++) {
        Move move = moves[i];
        Game new_game = game.clone();
        new_game.apply_move(move);
        minimax_results[i] = std::async(
            std::launch::async,
            &Engine::minimax,
            this,
            std::move(new_game),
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

    Evaluation best_evaluation = Evaluation(maximizing ? -999999 : 999999, Move(64,64,EMPTY,-1));
    for (int i = 0; i < moves.size(); i++) {
        int evaluation = minimax_results[i].get();
        Move move = moves[i];

        if (maximizing && evaluation > best_evaluation.eval) {
            best_evaluation = Evaluation(evaluation, move);
        }

        else if (!maximizing && evaluation < best_evaluation.eval) {
            best_evaluation = Evaluation(evaluation, move);
        }
    }

    std::cout << "bestmove " << best_evaluation.move.to_uci() << std::endl;// << " ponder " << best_evaluation.moves[1].to_uci() << std::endl;
}
