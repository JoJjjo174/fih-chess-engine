//
// Created by jonathan on 10/15/26.
//

#include "Move.h"

#include <iostream>

Move::Move(uint8_t from, uint8_t to, int8_t promotion) {
    this->from = from;
    this->to = to;
    this->promotion = promotion;
}

char Move::get_promotion_char(int8_t id) {
    switch (id) {
        case 0:
            return 'q';
        case 1:
            return 'n';
        case 2:
            return 'r';
        case 3:
            return 'b';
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
