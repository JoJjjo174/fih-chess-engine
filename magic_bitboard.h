//
// Created by jonathan on 10/22/26.
//

#ifndef FIH_MAGIC_BITBOARD_H
#define FIH_MAGIC_BITBOARD_H
#include <cstdint>

#endif //FIH_MAGIC_BITBOARD_H

struct magic_bitboard {
    uint64_t bitboard;
    uint8_t relevant_bits;
    int offset;
};
