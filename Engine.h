//
// Created by jonathan on 11/3/26.
//

#ifndef FIH_ENGINE_H
#define FIH_ENGINE_H
#include "Evaluation.h"
#include "Game.h"
#include "MoveGenerator.h"


class Engine {
private:
    MoveGenerator& generator;

    Evaluation minimax(Game game, int depth, int alpha, int beta, bool maximizing);
    int evaluate(Game game);

public:
    Engine(MoveGenerator& generator);
    std::vector<Evaluation> find_best_move(Game game, int max_depth);
};


#endif //FIH_ENGINE_H
