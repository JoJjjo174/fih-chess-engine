//
// Created by jonathan on 10/15/26.
//

#include "MoveGenerator.h"

#include <iostream>

MoveGenerator::MoveGenerator() {
    precompute_king_moves();
    precompute_knight_moves();
}

uint8_t MoveGenerator::vertical_change(uint8_t from, int8_t amount) {
    uint64_t new_square = from + 8*amount;
    return new_square;
}

uint8_t MoveGenerator::horizontal_change(uint8_t from, int8_t amount) {
    uint64_t new_square = from + amount;

    if ( (from/8) != (new_square/8) ) {
        new_square = 64;
    }

    return new_square;
}

void MoveGenerator::precompute_king_moves() {
    for (uint8_t square = 0; square < 64; square++) {
        uint64_t move_mask = 0;

        for (int8_t vertical = -1; vertical <= 1; vertical++) {
            for (int8_t horizontal = -1; horizontal <= 1; horizontal++) {
                if (vertical == 0 && horizontal == 0) {
                    continue;
                }

                uint8_t bit_location = horizontal_change(vertical_change(square, vertical), horizontal);
                if (bit_location < 64) {
                    move_mask |= (uint64_t)1 << bit_location;
                }
            }
        }

        king_moves[square] = move_mask;
    }
}

void MoveGenerator::precompute_knight_moves() {
    for (uint8_t square = 0; square < 64; square++) {
        uint64_t move_mask = 0;

        for (int8_t horizontal = -2; horizontal <= 2; horizontal++) {
            for (int8_t vertical = -2; vertical <= 2; vertical++) {
                if (abs(horizontal) + abs(vertical) != 3) {
                    continue;
                }

                uint8_t bit_location = horizontal_change(vertical_change(square, vertical), horizontal);
                if (bit_location < 64) {
                    move_mask |= (uint64_t)1 << bit_location;
                }
            }
        }

        knight_moves[square] = move_mask;
    }
}

uint64_t MoveGenerator::get_king_moves(uint8_t square, uint64_t blockers) {
    return king_moves[square] & ~blockers;
}

uint64_t MoveGenerator::get_knight_moves(uint8_t square, uint64_t blockers) {
    return knight_moves[square] & ~blockers;
}

std::vector<Move> MoveGenerator::generate_moves(Game game) {
    std::vector<Move> moves;

    uint64_t knight_moves_bitboard = get_knight_moves(27, game.get_blockers());


    for (int to_square = 0; to_square < 64; to_square++) {
        if (knight_moves_bitboard & ((uint64_t)1 << to_square)) {
            Move move(27, to_square);
            moves.push_back(move);
        }
    }
    return moves;
}
