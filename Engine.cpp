//
// Created by jonathan on 11/3/26.
//

#include "Engine.h"

#include <algorithm>
#include <atomic>
#include <cmath>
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
        std::popcount(game.get_piece_bitboard(PAWN) & game.white) * 100 +
        std::popcount(game.get_piece_bitboard(KNIGHT) & game.white) * 300 +
        std::popcount(game.get_piece_bitboard(BISHOP) & game.white) * 300 +
        std::popcount(game.get_piece_bitboard(ROOK) & game.white) * 500 +
        std::popcount(game.get_piece_bitboard(QUEEN) & game.white) * 900;

    int black =
        std::popcount(game.get_piece_bitboard(PAWN) & game.black) * 100 +
        std::popcount(game.get_piece_bitboard(KNIGHT) & game.black) * 300 +
        std::popcount(game.get_piece_bitboard(BISHOP) & game.black) * 300 +
        std::popcount(game.get_piece_bitboard(ROOK) & game.black) * 500 +
        std::popcount(game.get_piece_bitboard(QUEEN) & game.black) * 900;

    white += std::popcount(generator.get_pseudo_controlled_squares(game, true));
    black += std::popcount(generator.get_pseudo_controlled_squares(game, false));

    return white - black;
}

void Engine::sort_moves(std::vector<Move> &moves, uint8_t predicted_best_move_index) {
    if (predicted_best_move_index != 255) {
        moves[predicted_best_move_index].score += 4000;
    }

    std::ranges::sort(moves, [] (const Move& move1, const Move& move2) {
       return move2.score < move1.score;
    });
}

int Engine::minimax(Game game, int depth, int alpha, int beta, bool maximizing, int ply, std::atomic<bool> &interrupt) {
    uint64_t hash = game.get_zobrist_hash();
    TranspositionEntry entry;
    {
        std::lock_guard<std::mutex> lock(transposition_mutex);
        entry = transposition_table[hash & ((1<<25)-1)];
    }

    uint8_t predicted_best_move_index = 255;

    if (entry.hash == hash && entry.depth >= depth) {
        predicted_best_move_index = entry.best_move_index;

        int corrected_entry_evaluation = entry.evaluation;
        if (corrected_entry_evaluation >= 100000) {
            corrected_entry_evaluation -= ply;
        } else if (corrected_entry_evaluation <= -100000) {
            corrected_entry_evaluation += ply;
        }

        if (entry.flag == EXACT) {
            return corrected_entry_evaluation;
        }
        if (entry.flag == LOWERBOUND && corrected_entry_evaluation >= beta) {
            return corrected_entry_evaluation;
        }
        if (entry.flag == UPPERBOUND && corrected_entry_evaluation <= alpha) {
            return corrected_entry_evaluation;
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
        return game.turn ? -101000+ply : 101000-ply;
    }

    int original_alpha = alpha;
    int original_beta = beta;
    int best_evaluation = maximizing ? -999999 : 999999;
    uint8_t best_move_index = 255;
    sort_moves(moves, predicted_best_move_index);

    int move_index = 0;
    for (Move move : moves) {
        Game new_game = game.clone();
        new_game.apply_move(move);
        int evaluation = minimax(new_game, depth-1, alpha, beta, !maximizing, ply+1, interrupt);

        if (maximizing) {
            if (evaluation > best_evaluation) {
                best_evaluation = evaluation;
                best_move_index = move_index;
            }
            alpha = std::max(alpha, evaluation);
        }

        else {
            if (evaluation < best_evaluation) {
                best_evaluation = evaluation;
                best_move_index = move_index;
            }
            beta = std::min(beta, evaluation);
        }

        if (interrupt) {
            return 0;
        }

        if (beta <= alpha) {
            break;
        }
        move_index++;
    }

    TTFlag flag;
    if (best_evaluation <= original_alpha) {
        flag = UPPERBOUND;
    } else if (best_evaluation >= original_beta) {
        flag = LOWERBOUND;
    } else {
        flag = EXACT;
    }

    int tt_evaluation = best_evaluation;
    if (tt_evaluation >= 100000) {
        tt_evaluation+=ply;
    } else if (tt_evaluation <= -100000) {
        tt_evaluation-=ply;
    }

    entry.hash = hash;
    entry.evaluation = tt_evaluation;
    entry.depth = depth;
    entry.best_move_index = best_move_index;
    entry.flag = flag;
    {
        std::lock_guard<std::mutex> lock(transposition_mutex);
        transposition_table[hash & ((1<<25)-1)] = entry;
    }

    return best_evaluation;
}

void Engine::find_best_move(Game game, int depth, std::atomic<bool>& interrupt, int time_limit) {
    auto start_time = std::chrono::high_resolution_clock::now();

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

    if (time_limit > 0) {
        std::thread timer_thread([&interrupt, time_limit]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(time_limit));
            interrupt = true;
        });
        timer_thread.detach();
    }

    Evaluation best_evaluation = Evaluation(maximizing ? -999999 : 999999, Move(64,64,EMPTY,-1));
    for (int current_depth = 1; current_depth <= depth; current_depth++) {
        std::future<int> minimax_results[moves.size()];
        for (int i = 0; i < moves.size(); i++) {
            Move move = moves[i];
            Game new_game = game.clone();
            new_game.apply_move(move);
            minimax_results[i] = std::async(
                std::launch::async,
                &Engine::minimax,
                this,
                new_game,
                current_depth-1,
                alpha,
                beta,
                !maximizing,
                1,
                std::ref(interrupt)
            );
        }

        Evaluation current_best_evaluation = Evaluation(maximizing ? -999999 : 999999, Move(64,64,EMPTY,-1));
        for (int i = 0; i < moves.size(); i++) {
            int evaluation = minimax_results[i].get();
            Move move = moves[i];

            if (!interrupt && ((maximizing && evaluation > current_best_evaluation.eval) || (!maximizing && evaluation < current_best_evaluation.eval))) {
                current_best_evaluation = Evaluation(evaluation, move);
            }
        }

        if (!interrupt) {
            best_evaluation = current_best_evaluation;
            print_info(current_depth, maximizing, start_time, best_evaluation);
        } else {
            break;
        }
    }

    std::cout << "bestmove " << best_evaluation.move.to_uci() << std::endl;// << " ponder " << best_evaluation.moves[1].to_uci() << std::endl;
}

void Engine::print_info(int depth, bool turn, auto start_time, Evaluation evaluation) const {
    bool mate = false;
    if (abs(evaluation.eval) > 100000) {
        mate = true;
        if (evaluation.eval > 100000) {
            evaluation.eval = 101000 - evaluation.eval;
        } else {
            evaluation.eval = -(evaluation.eval + 101000);
        }
        evaluation.eval = std::ceil((float)evaluation.eval/(float)2);
    }

    auto now = std::chrono::high_resolution_clock::now();
    long duration = std::chrono::duration_cast<std::chrono::milliseconds>(now-start_time).count();

    std::cout << "info depth " << depth << " score " << (mate ? "mate " : "cp ") << (turn ? evaluation.eval : -evaluation.eval) << " time " << duration << " pv " << evaluation.move.to_uci() << std::endl;
}
