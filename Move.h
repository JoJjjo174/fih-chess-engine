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
public:
    Move(uint8_t from, uint8_t to);
    std::string to_uci();
};


#endif //FIH_MOVE_H
