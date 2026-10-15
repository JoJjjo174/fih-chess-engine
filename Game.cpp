//
// Created by jonathan on 10/15/26.
//

#include "Game.h"

#include <iostream>
#include <iterator>
#include <sstream>
#include <vector>

Game::Game(uint64_t white, uint64_t black, uint64_t pawns, uint64_t bishops, uint64_t knights, uint64_t rooks, uint64_t queens, uint64_t kings) {
    this->white = white;
    this->black = black;
    this->pawns = pawns;
    this->bishops = bishops;
    this->knights = knights;
    this->rooks = rooks;
    this->queens = queens;
    this->kings = kings;
}

Game Game::parse_fen(std::string fen) {
    std::vector<std::string> parts; // Vektor ist wie eine Liste
    std::istringstream iss(fen);    // Klasse zum processen von Strings
    std::string token;

    while (iss >> token) {
        parts.push_back(token);
    }

    if (parts.size() != 6) {
        return NULL;
    }

    // -------------- Parse pieces --------------

    std::string ranks_string = parts[0];
    std::vector<std::string> ranks;
    size_t start = 0;
    size_t end = ranks_string.find('/');

    while (end != std::string::npos) {
        ranks.push_back(ranks_string.substr(start, end - start));
        start = end + 1;
        end = ranks_string.find('/', start);
    }

    ranks.push_back(ranks_string.substr(start));

    if (ranks.size() != 8) {
        return NULL;
    }

    uint64_t white = 0;
    uint64_t black = 0;
    uint64_t pawns = 0;
    uint64_t bishops = 0;
    uint64_t knights = 0;
    uint64_t rooks = 0;
    uint64_t queens = 0;
    uint64_t kings = 0;

    for (int rank_i = 7; rank_i >= 0; rank_i--) {
        std::string rank = ranks[7-rank_i];

        int file_i = 0;
        for (int char_i = 0; char_i < rank.length(); char_i++) {
            char piece_char = rank[char_i];

            if (piece_char >= 49 && piece_char <= 56) {
                file_i += piece_char;
                continue;
            }

            int bit_position = rank_i*8 + file_i;

            switch (std::tolower(piece_char)) {
                case 'p':
                    pawns |= (uint64_t)1 << bit_position;
                    break;
                case 'b':
                    bishops |= (uint64_t)1 << bit_position;
                    break;
                case 'n':
                    knights |= (uint64_t)1 << bit_position;
                    break;
                case 'r':
                    rooks |= (uint64_t)1 << bit_position;
                    break;
                case 'q':
                    queens |= (uint64_t)1 << bit_position;
                    break;
                case 'k':
                    kings |= (uint64_t)1 << bit_position;
                    break;
                default:
                    return NULL;
            }

            if (piece_char >= 65 && piece_char <= 90) {
                white |= (uint64_t)1 << bit_position;
            } else {
                black |= (uint64_t)1 << bit_position;
            }

            file_i++;
        }
    }

    Game game(white, black, pawns, bishops, rooks, queens, kings);
    return game;
}
