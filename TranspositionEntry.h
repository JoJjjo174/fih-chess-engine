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
    Move best_move = Move(0, 0, EMPTY, -1);
    int evaluation = 0;
    uint8_t depth = 0;
    TTFlag flag = EMPTY_FLAG;
};
