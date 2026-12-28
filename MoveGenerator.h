//
// Created by jonathan on 10/15/26.
//

#ifndef FIH_MOVEGENERATOR_H
#define FIH_MOVEGENERATOR_H
#include <vector>

#include "Game.h"
#include "MagicBitboard.h"
#include "Move.h"


class MoveGenerator {
private:
    static inline uint64_t king_moves[64];
    static inline uint64_t knight_moves[64];
    static inline uint64_t white_pawn_captures[64];
    static inline uint64_t black_pawn_captures[64];
    static inline uint64_t rook_blocker_masks[64];
    static inline uint64_t bishop_blockers_masks[64];
    static inline MagicBitboard rook_magic_bitboards[64];
    static inline MagicBitboard bishop_magic_bitboards[64];
    static inline uint64_t rook_moves[102400];
    static inline uint64_t bishop_moves[5248];
    static inline uint64_t rays[64][64];

    void precompute_king_moves();
    void precompute_knight_moves();
    void precompute_pawn_captures();
    void precompute_rook_blocker_masks();
    void precompute_bishop_blocker_masks();
    void precompute_rook_moves();
    void precompute_bishop_moves();
    void precompute_rays();

    std::vector<uint64_t> generate_all_occupancies(uint64_t mask);
    uint64_t calculate_rook_moves_slow(uint8_t square, uint64_t blockers);
    uint64_t calculate_bishop_moves_slow(uint8_t square, uint64_t blockers);
    MagicBitboard calculate_magic(int square, bool is_rook, int offset);

    uint64_t get_pseudo_legal_king_moves(uint8_t square, Game game) const;
    uint64_t get_pseudo_legal_knight_moves(uint8_t square, uint64_t blockers) const;
    uint64_t get_pseudo_legal_pawn_moves(uint8_t square, uint64_t own_pieces, uint64_t opponent_pieces, bool colour, int en_passant) const;
    uint64_t get_pseudo_legal_rook_moves(uint8_t square, uint64_t own_pieces, uint64_t opponent_pieces) const;
    uint64_t get_pseudo_legal_bishop_moves(uint8_t square, uint64_t own_pieces, uint64_t opponent_pieces) const;
    uint64_t get_pseudo_legal_queen_moves(uint8_t square, uint64_t own_pieces, uint64_t opponent_pieces) const;
    uint64_t get_pseudo_legal_moves(Game game, Piece piece, uint8_t square) const;

    uint8_t vertical_change(uint8_t from, int8_t amount);
    uint8_t horizontal_change(uint8_t from, int8_t amount);

    uint64_t get_attackers(Game game, uint8_t square, bool attacker_colour, bool ignore_king = false) const;
    uint64_t get_potential_sliding_attackers(uint8_t square, uint64_t opponent, uint64_t opponent_sliders) const;

    static GameState get_game_state(bool moves_empty, bool in_check);

public:
    MoveGenerator();
    std::vector<Move> generate_moves(Game& game) const;
    uint64_t get_pseudo_controlled_squares(Game& game, bool colour) const;
};


#endif //FIH_MOVEGENERATOR_H
