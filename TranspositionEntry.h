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
    uint64_t hash = 0;
    Move best_move = Move(64, 64, EMPTY, -1);
    int evaluation = 0;
    uint8_t depth = 0;
    TTFlag flag = EMPTY_FLAG;
};

/* half the size (16) instead of 32 Bytes
struct TranspositionEntryOptimized {
    uint64_t hash;
    int evaluation;
    uint8_t best_move_index;
    uint8_t depth;
    uint8_t flag;
};
*/
