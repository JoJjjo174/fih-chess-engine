//
// Created by jonathan on 10/15/26.
//

#ifndef FIH_MOVE_H
#define FIH_MOVE_H
#include <cstdint>
#include <string>


class Move {
private:
    uint8_t from;
    uint8_t to;
    int8_t promotion;
    char get_promotion_char(int8_t id);

public:
    Move(uint8_t from, uint8_t to, int8_t promotion=-1);
    std::string to_uci();
};


#endif //FIH_MOVE_H
