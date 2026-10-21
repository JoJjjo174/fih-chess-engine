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
    uint64_t white_pawn_captures[64];
    uint64_t black_pawn_captures[64];

    void precompute_king_moves();
    void precompute_knight_moves();
    void precompute_pawn_captures();

    std::vector<uint64_t> generate_all_rook_blockers(uint64_t mask);
    uint64_t get_rook_mask(uint8_t square);

    uint64_t get_king_moves(uint8_t square, uint64_t blockers) const;
    uint64_t get_knight_moves(uint8_t square, uint64_t blockers) const;
    uint64_t get_pawn_moves(uint8_t square, uint64_t own_pieces, uint64_t opponent_pieces, bool colour, int en_passant) const;

    uint8_t vertical_change(uint8_t from, int8_t amount);
    uint8_t horizontal_change(uint8_t from, int8_t amount);

public:
    MoveGenerator();
    std::vector<Move> generate_moves(Game game) const;
};


#endif //FIH_MOVEGENERATOR_H
