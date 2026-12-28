//
// Created by jonathan on 10/15/26.
//

#ifndef FIH_ZEST_H
#define FIH_ZEST_H
#include <cstdint>
#include <string>

#include "GameState.h"
#include "Move.h"


class Game {
private:
    Piece pieces[64];
    bool piece_colours[64];
    uint64_t piece_bitboards[6];
    uint64_t zobrist_hash;

    void initialize_piece_array();

    uint64_t initialize_zobrist_hash();
    int get_piece_zobrist_index(uint8_t square, Piece piece, bool colour) const;

public:
    uint64_t white;
    uint64_t black;
    bool turn;
    uint8_t castling;
    int en_passant;
    uint16_t hmoves_capture_pawn;
    uint16_t turn_number;
    static inline uint64_t zobrist_keys[793];

    GameState game_state;

    Game(
        uint64_t white = 0xffff,
        uint64_t black = 0xffff000000000000,
        uint64_t pawns = 0xff00000000ff00,
        uint64_t bishops = 0x2400000000000024,
        uint64_t knights = 0x4200000000000042,
        uint64_t rooks = 0x8100000000000081,
        uint64_t queens = 0x800000000000008,
        uint64_t kings = 0x1000000000000010,
        bool turn = true,
        uint8_t castling = 0b1111,
        int en_passant = -1,
        uint16_t hmoves_capture_pawn = 0,
        uint16_t turn_number = 1
    );
    Game(
        uint64_t zobrist_hash,
        uint64_t white = 0xffff,
        uint64_t black = 0xffff000000000000,
        uint64_t pawns = 0xff00000000ff00,
        uint64_t bishops = 0x2400000000000024,
        uint64_t knights = 0x4200000000000042,
        uint64_t rooks = 0x8100000000000081,
        uint64_t queens = 0x800000000000008,
        uint64_t kings = 0x1000000000000010,
        bool turn = true,
        uint8_t castling = 0b1111,
        int en_passant = -1,
        uint16_t hmoves_capture_pawn = 0,
        uint16_t turn_number = 1
    );
    static Game parse_fen(std::string fen);
    static void initialize_zobrist_keys();

    std::string get_fen() const;

    char get_piece_char(uint8_t square) const;
    uint64_t get_piece_bitboard(Piece piece) const;
    void print();
    Game clone() const;
    void apply_move(Move move);
    uint64_t get_zobrist_hash();

    void removePiece(uint8_t square);
    void setPiece(uint8_t square, Piece piece, bool colour);
    Piece get_piece(uint8_t square);
    bool get_piece_colour(uint8_t square);
};


#endif //FIH_ZEST_H
