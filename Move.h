//
// Created by jonathan on 10/15/26.
//

#ifndef FIH_MOVE_H
#define FIH_MOVE_H
#include <cstdint>
#include <string>

#include "Piece.h"


class Move {
private:
    char get_promotion_char(int8_t id);

public:
    uint8_t from;
    uint8_t to;
    Piece piece;
    int8_t promotion;
    uint16_t score;

    Move(uint8_t from, uint8_t to, Piece piece, int8_t promotion=-1, uint16_t score=0);
    static Move from_uci(const std::string &uci, uint64_t pawns, uint64_t rooks, uint64_t knights, uint64_t bishops, uint64_t queens);
    std::string to_uci();
    bool equals(Move other_move) const;
};


#endif //FIH_MOVE_H
