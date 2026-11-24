//
// Created by jonathan on 10/15/26.
//

#include "Move.h"

#include <iostream>

#include "Game.h"

Move::Move(uint8_t from, uint8_t to, Piece piece, int8_t promotion, uint16_t score) {
    this->from = from;
    this->to = to;
    this->piece = piece;
    this->promotion = promotion;
    this->score = score;
}

bool Move::equals(Move other_move) const {
    // !!! only works between two valid moves in the same position (because piece isn't compared)
    return
        from == other_move.from &&
        to == other_move.to &&
        promotion == other_move.promotion;
}

Move Move::from_uci(const std::string& uci, uint64_t pawns, uint64_t rooks, uint64_t knights, uint64_t bishops, uint64_t queens) {
    const int from_file = uci.at(0) - 'a';
    const int from_rank = uci.at(1) - '1';
    const int to_file = uci.at(2) - 'a';
    const int to_rank = uci.at(3) - '1';

    uint8_t from = from_rank*8+from_file;
    uint8_t to = to_rank*8+to_file;

    const char promotion_char = uci.size() == 5 ? uci.at(4) : '-';
    int8_t promotion;
    switch (promotion_char) {
        case 'q':
            promotion = QUEEN;
            break;
        case 'n':
            promotion = KNIGHT;
            break;
        case 'r':
            promotion = ROOK;
            break;
        case 'b':
            promotion = BISHOP;
            break;
        default:
            promotion = -1;
            break;
    }
    Piece move_piece;
    uint64_t from_mask = (uint64_t)1 << from;
    if (from_mask & pawns) {
        move_piece = PAWN;
    }
    else if (from_mask & knights) {
        move_piece = KNIGHT;
    }
    else if (from_mask & bishops) {
        move_piece = BISHOP;
    }
    else if (from_mask & rooks) {
        move_piece = ROOK;
    }
    else if (from_mask & queens) {
        move_piece = QUEEN;
    }
    else {
        move_piece = KING;
    }

    return {from, to, move_piece, promotion};
}

char Move::get_promotion_char(int8_t id) {
    switch (id) {
        case QUEEN:
            return 'q';
        case KNIGHT:
            return 'n';
        case ROOK:
            return 'r';
        case BISHOP:
            return 'b';
        default:
            return '-';
    }
}

std::string Move::to_uci() {
    uint8_t from_rank = from / 8;
    uint8_t from_file = from % 8;

    uint8_t to_rank = to / 8;
    uint8_t to_file = to % 8;

    std::string uci_string = std::string() + (char)(from_file+97) + (char)(from_rank+49) + (char)(to_file+97) + (char)(to_rank+49);

    if (promotion != -1) {
        uci_string += get_promotion_char(promotion);
    }

    return uci_string;
}
