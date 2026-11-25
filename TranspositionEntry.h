//
// Created by jonat on 23.11.2026.
//

#ifndef FIH_TRANSPOSITIONENTRY_H
#define FIH_TRANSPOSITIONENTRY_H
#include <cstdint>

#include "Move.h"
#include "TTFlag.h"

#endif //FIH_TRANSPOSITIONENTRY_H

struct TranspositionEntry {
    uint64_t hash;
    int evaluation;
    uint8_t best_move_index; // Max amount of moves in a position: 218
    uint8_t depth;
    int8_t flag;
};
