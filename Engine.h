//
// Created by jonathan on 11/3/26.
//

#ifndef FIH_ENGINE_H
#define FIH_ENGINE_H
#include <atomic>

#include "Evaluation.h"
#include "Game.h"
#include "MoveGenerator.h"


class Engine {
private:
    MoveGenerator& generator;
    int evaluate(Game game);
    Evaluation minimax(Game game, int depth, int alpha, int beta, bool maximizing, std::atomic<bool>& interrupt);

public:
    Engine(MoveGenerator& generator);
    Evaluation find_best_move(Game game, int depth, std::atomic<bool> &interrupt, int time_limit=-1);

};


#endif //FIH_ENGINE_H
