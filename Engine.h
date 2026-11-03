//
// Created by jonathan on 11/3/26.
//

#ifndef FIH_ENGINE_H
#define FIH_ENGINE_H
#include "Game.h"
#include "MoveGenerator.h"


class Engine {
private:
    MoveGenerator generator;

    int minimax(Game game, int depth, int alpha, int beta, bool maximizing);
    int evaluate(Game game);

public:
    Engine(MoveGenerator generator);
    int find_best_move(Game game, int max_depth);
};


#endif //FIH_ENGINE_H
