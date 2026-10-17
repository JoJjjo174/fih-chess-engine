//
// Created by jonathan on 10/15/26.
//

#include "Game.h"

#include <iostream>
#include <iterator>
#include <sstream>
#include <vector>

Game::Game(uint64_t white, uint64_t black, uint64_t pawns, uint64_t bishops, uint64_t knights, uint64_t rooks, uint64_t queens, uint64_t kings, bool turn, uint8_t castling, int en_passant, uint16_t hmoves_capture_pawn, uint16_t turn_number) {
    this->white = white;
    this->black = black;
    this->pawns = pawns;
    this->bishops = bishops;
    this->knights = knights;
    this->rooks = rooks;
    this->queens = queens;
    this->kings = kings;
    this->turn = turn;
    this->castling = castling;
    this->en_passant = en_passant;
    this->hmoves_capture_pawn = hmoves_capture_pawn;
    this->turn_number = turn_number;
}

uint64_t Game::get_blockers() {
    return turn ? white : black;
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

    // -------------- Turn --------------
    bool turn = parts[1][0] == 'w';

    // -------------- Castling --------------
    std::string castling_string = parts[2];

    uint8_t castling = 0;
    for (int i = 0; i < castling_string.size(); i++) {
        switch (castling_string[i]) {
            case 'K':
                castling |= (uint8_t)1 << 3;
                break;

            case 'Q':
                castling |= (uint8_t)1 << 2;
                break;

            case 'k':
                castling |= (uint8_t)1 << 1;
                break;

            case 'q':
                castling |= (uint8_t)1;
                break;

            case '-':
                break;

            default:
                return NULL;
        }
    }

    // -------------- en passant --------------
    std::string en_passant_string = parts[3];

    int en_passant = -1;
    if (en_passant_string[0] != '-') {
        int file = en_passant_string[0] - 97;
        int rank = en_passant_string[1] - 49;
        en_passant = rank*8 + file;
    }

    // -------------- half moves since capture or pawn move --------------
    std::string half_moves_string = parts[4];
    uint16_t hmoves_capture_pawn = std::stoi(half_moves_string);

    // -------------- turn number --------------
    std::string turn_number_string = parts[5];
    uint16_t turn_number = std::stoi(turn_number_string);

    Game game(white, black, pawns, bishops, knights, rooks, queens, kings, turn, castling, en_passant, hmoves_capture_pawn, turn_number);
    return game;
}
