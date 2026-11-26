//
// Created by jonathan on 11/3/26.
//

#ifndef FIH_ENGINE_H
#define FIH_ENGINE_H
#include <atomic>

#include "Evaluation.h"
#include "Game.h"
#include "MoveGenerator.h"
#include "TranspositionEntry.h"


class Engine {
private:
    MoveGenerator& generator;
    static inline std::vector<TranspositionEntry> transposition_table; // 2^25 Entries * 32 Bytes per Entry = 1 Gigabyte
    std::mutex transposition_mutex;

    void sort_moves(std::vector<Move>& moves, uint8_t predicted_best_move_index);
    int evaluate(Game game);
    int minimax(Game game, int depth, int alpha, int beta, bool maximizing, int ply, std::atomic<bool> &interrupt);
    void print_info(int depth, bool turn, Evaluation evaluation) const;
    void start_timer(std::atomic<bool> &interrupt, int time);

public:
    Engine(MoveGenerator& generator);
    void find_best_move(Game game, int depth, std::atomic<bool> &interrupt, int time_limit=-1);

};


#endif //FIH_ENGINE_H
