//
// Created by jonathan on 10/15/26.
//

#include "Move.h"

#include <iostream>

Move::Move(uint8_t from, uint8_t to) {
    this->from = from;
    this->to = to;
}

std::string Move::to_uci() {
    uint8_t from_rank = from / 8;
    uint8_t from_file = from % 8;

    uint8_t to_rank = to / 8;
    uint8_t to_file = to % 8;

    return std::string() + (char)(from_file+97) + (char)(from_rank+49) + (char)(to_file+97) + (char)(to_rank+49);
}
