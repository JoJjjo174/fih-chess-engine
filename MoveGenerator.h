//
// Created by jonathan on 10/15/26.
//

#ifndef FIH_MOVEGENERATOR_H
#define FIH_MOVEGENERATOR_H
#include <vector>

#include "Game.h"
#include "Move.h"


class MoveGenerator {
private:
    uint64_t king_moves[64];
    uint64_t knight_moves[64];

    void precompute_king_moves();
    void precompute_knight_moves();

    uint64_t get_king_moves(uint8_t square, uint64_t blockers);
    uint64_t get_knight_moves(uint8_t square, uint64_t blockers);

    uint8_t vertical_change(uint8_t from, int8_t amount);
    uint8_t horizontal_change(uint8_t from, int8_t amount);

public:
    MoveGenerator();
    std::vector<Move> generate_moves(Game game);
};


#endif //FIH_MOVEGENERATOR_H
