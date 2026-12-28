//
// Created by jonathan on 10/15/26.
//

#include "MoveGenerator.h"

#include <cstring>
#include <filesystem>
#include <iostream>
#include <random>
#include <fstream>

MoveGenerator::MoveGenerator() {
    precompute_king_moves();
    precompute_knight_moves();
    precompute_pawn_captures();
    precompute_rook_blocker_masks();
    precompute_bishop_blocker_masks();
    precompute_rook_moves();
    precompute_bishop_moves();
    precompute_rays();
}

uint8_t MoveGenerator::vertical_change(uint8_t from, int8_t amount) {
    uint64_t new_square = from + 8*amount;
    return new_square;
}

uint8_t MoveGenerator::horizontal_change(uint8_t from, int8_t amount) {
    uint64_t new_square = from + amount;

    if ( (from/8) != (new_square/8) ) {
        new_square = 64;
    }

    return new_square;
}

uint64_t MoveGenerator::get_attackers(Game game, uint8_t square, bool attacker_colour, bool ignore_king) const {
    uint64_t colour_bitboard = attacker_colour ?
        game.white : game.black;

    uint64_t remove_king_bitboard = ~0;
    if (ignore_king) {
        uint64_t own_pieces = !attacker_colour ?
            game.white : game.black;

        remove_king_bitboard = ~(own_pieces & game.get_piece_bitboard(KING));
    }

    uint64_t attacker_bitboard = 0;

    attacker_bitboard |= knight_moves[square] & (colour_bitboard & game.get_piece_bitboard(KNIGHT));
    attacker_bitboard |= king_moves[square] & (colour_bitboard & game.get_piece_bitboard(KING));

    uint64_t pawn_locations = attacker_colour ?
        black_pawn_captures[square] : white_pawn_captures[square];
    attacker_bitboard |= pawn_locations & (colour_bitboard & game.get_piece_bitboard(PAWN));


    uint64_t relevant_blockers_rooks = (game.white | game.black) & rook_blocker_masks[square] & remove_king_bitboard;
    MagicBitboard rook_magic = rook_magic_bitboards[square];
    uint64_t rook_key = ((relevant_blockers_rooks * rook_magic.bitboard) >> (64 - rook_magic.relevant_bits)) + rook_magic.offset;
    uint64_t rook_locations = rook_moves[rook_key];
    attacker_bitboard |= rook_locations & (colour_bitboard & (game.get_piece_bitboard(ROOK) | game.get_piece_bitboard(QUEEN)));

    uint64_t relevant_blockers_bishops = (game.white | game.black) & bishop_blockers_masks[square] & remove_king_bitboard;
    MagicBitboard bishop_magic = bishop_magic_bitboards[square];
    uint64_t bishop_key = ((relevant_blockers_bishops * bishop_magic.bitboard) >> (64 - bishop_magic.relevant_bits)) + bishop_magic.offset;
    uint64_t bishop_locations = bishop_moves[bishop_key];
    attacker_bitboard |= bishop_locations & (colour_bitboard & (game.get_piece_bitboard(BISHOP) | game.get_piece_bitboard(QUEEN)));

    return attacker_bitboard;
}

uint64_t MoveGenerator::get_potential_sliding_attackers(uint8_t square, uint64_t opponent, uint64_t opponent_sliders) const {
    uint64_t rook_blockers = opponent & rook_blocker_masks[square];
    MagicBitboard rook_magic = rook_magic_bitboards[square];
    uint64_t rook_key = ((rook_blockers  * rook_magic.bitboard) >> (64 - rook_magic.relevant_bits)) + rook_magic.offset;
    uint64_t rook_rays = rook_moves[rook_key];

    uint64_t bishop_blockers = opponent & bishop_blockers_masks[square];
    MagicBitboard bishop_magic = bishop_magic_bitboards[square];
    uint64_t bishop_key = ((bishop_blockers  * bishop_magic.bitboard) >> (64 - bishop_magic.relevant_bits)) + bishop_magic.offset;
    uint64_t bishop_rays = bishop_moves[bishop_key];

    return (rook_rays | bishop_rays) & opponent_sliders;
}

void MoveGenerator::precompute_rays() {
    for (uint8_t square1 = 0; square1 < 64; square1++) {
        for (uint8_t square2 = 0; square2 < 64; square2++) {
            if (square1 == square2) {
                rays[square1][square2] = 0;
                continue;
            }

            uint8_t min_square = std::min(square1, square2);
            uint8_t max_square = std::max(square1, square2);

            uint8_t min_square_rank = min_square / 8;
            uint8_t max_square_rank = max_square / 8;
            uint8_t min_square_file = min_square % 8;
            uint8_t max_square_file = max_square % 8;

            uint64_t ray = 0;
            // horizontal
            if (min_square_rank == max_square_rank) {
                for (int i = min_square+1; i < max_square; i++) {
                    ray |= (uint64_t)1 << i;
                }
            }

            // vertical
            else if (min_square_file == max_square_file) {
                for (int i = 1; i < (max_square_rank-min_square_rank); i++) {
                    ray |= (uint64_t)1 << (min_square+i*8);
                }
            }

            // schräg links nach rechts
            else if (((max_square-min_square) % 9) == 0) {
                for (int i = 1; i < (max_square_rank-min_square_rank); i++) {
                    ray |= (uint64_t)1 << (min_square+i*9);
                }
            }

            // schräg rechts nach links
            else if (((max_square-min_square) % 7) == 0) {
                for (int i = 1; i < (max_square_rank-min_square_rank); i++) {
                    ray |= (uint64_t)1 << (min_square+i*7);
                }
            }

            rays[square1][square2] = ray;
        }
    }

    // Bug!: schräge slider line wraps
}

void MoveGenerator::precompute_king_moves() {
    for (uint8_t square = 0; square < 64; square++) {
        uint64_t move_mask = 0;

        for (int8_t vertical = -1; vertical <= 1; vertical++) {
            for (int8_t horizontal = -1; horizontal <= 1; horizontal++) {
                if (vertical == 0 && horizontal == 0) {
                    continue;
                }

                uint8_t bit_location = horizontal_change(vertical_change(square, vertical), horizontal);
                if (bit_location < 64) {
                    move_mask |= (uint64_t)1 << bit_location;
                }
            }
        }

        king_moves[square] = move_mask;
    }
}

void MoveGenerator::precompute_knight_moves() {
    for (uint8_t square = 0; square < 64; square++) {
        uint64_t move_mask = 0;

        for (int8_t horizontal = -2; horizontal <= 2; horizontal++) {
            for (int8_t vertical = -2; vertical <= 2; vertical++) {
                if (abs(horizontal) + abs(vertical) != 3) {
                    continue;
                }

                uint8_t bit_location = horizontal_change(vertical_change(square, vertical), horizontal);
                if (bit_location < 64) {
                    move_mask |= (uint64_t)1 << bit_location;
                }
            }
        }

        knight_moves[square] = move_mask;
    }
}

void MoveGenerator::precompute_pawn_captures() {
    int8_t colour_multipliers[2] = {-1, 1};

    for (uint8_t square = 0; square < 64; square++) {
        for (int8_t colour_multiplier : colour_multipliers) {
            uint64_t capture_mask = 0;

            for (int8_t direction : colour_multipliers) {
                uint8_t bit_location = horizontal_change(vertical_change(square, colour_multiplier), direction);
                if (bit_location < 64) {
                    capture_mask |= (uint64_t)1 << bit_location;
                }
            }

            if (colour_multiplier == 1) {
                white_pawn_captures[square] = capture_mask;
            } else {
                black_pawn_captures[square] = capture_mask;
            }
        }
    }
}

std::vector<uint64_t> MoveGenerator::generate_all_occupancies(uint64_t mask) {
    std::vector<int> indices;

    for (int i = 0; i < 64; i++) {
        if (mask & ((uint64_t)1 << i)) {
            indices.push_back(i);
        }
    }

    int combinations = (uint64_t)1 << indices.size(); // Wie 2^indices.size()
    std::vector<uint64_t> blocker_bitboards;

    for (int pattern = 0; pattern < combinations; pattern++) {
        uint64_t blocker_bitboard = 0;
        for (int blocker_bit_index = 0; blocker_bit_index < indices.size(); blocker_bit_index++) {
            uint64_t bit = (pattern >> blocker_bit_index) & 1;
            blocker_bitboard |= bit << indices[blocker_bit_index];
        }
        blocker_bitboards.push_back(blocker_bitboard);
    }

    return blocker_bitboards;
}

void MoveGenerator::precompute_rook_blocker_masks() {
    for (int square = 0; square < 64; square++) {
        uint8_t rank = square / 8;
        uint8_t file = square % 8;

        uint64_t mask = 0;
        for (int i = 1; i < 7; i++) {
            uint8_t to_square_rank = 8*i+file;
            uint8_t to_square_file = 8*rank+i;

            if (to_square_rank != square) {
                mask |= (uint64_t)1 << to_square_rank;
            }
            if (to_square_file != square) {
                mask |= (uint64_t)1 << to_square_file;
            }
        }

        rook_blocker_masks[square] = mask;
    }
}

void MoveGenerator::precompute_bishop_blocker_masks() {
    for (int square = 0; square < 64; square++) {

        uint64_t mask = 0;
        for (int add = 1; add <= 6; add++) {
            for (int y_axis : {-1, 1}) {
                for (int x_axis : {-1, 1}) {

                    uint8_t to_square = horizontal_change(vertical_change(square, add*y_axis), add*x_axis);
                    if (to_square < 64) {

                        uint8_t rank = to_square / 8;
                        uint8_t file = to_square % 8;

                        if ((rank >= 1 && rank <=6) && (file >= 1 && file <=6)) {
                            mask |= (uint64_t)1 << to_square;
                        }
                    }

                }
            }
        }

        bishop_blockers_masks[square] = mask;
    }
}

uint64_t MoveGenerator::calculate_rook_moves_slow(uint8_t square, uint64_t blockers) {
    uint64_t moves = 0;

    for (bool axis : {true, false}) {
        for (int8_t direction : {-1, 1}) {

            uint8_t to_square = square;
            while (true) {
                if (((uint64_t)1 << to_square) & blockers) {
                    break;
                }

                to_square = axis ?
                    horizontal_change(to_square, direction) :
                    vertical_change(to_square, direction);

                if (to_square > 63) {
                    break;
                }
                moves |= (uint64_t)1 << to_square;
            }
        }
    }

    return moves;
}

uint64_t MoveGenerator::calculate_bishop_moves_slow(uint8_t square, uint64_t blockers) {
    uint64_t moves = 0;

    for (int y_axis : {-1, 1}) {
        for (int x_axis : {-1, 1}) {
            for (int add = 1; add <= 6; add++) {

                uint8_t to_square = horizontal_change(vertical_change(square, add*y_axis), add*x_axis);
                if (to_square > 63) {
                    break;
                }

                moves |= (uint64_t)1 << to_square;
                if (((uint64_t)1 << to_square) & blockers) {
                    break;
                }
            }
        }
    }

    return moves;
}

MagicBitboard MoveGenerator::calculate_magic(int square, bool is_rook, int offset) {
    uint64_t mask = is_rook ?
        rook_blocker_masks[square] :
        bishop_blockers_masks[square];

    std::vector<uint64_t> occupancies = generate_all_occupancies(mask);
    uint64_t legal_moves[occupancies.size()];
    for (int i = 0; i < occupancies.size(); i++) {
        legal_moves[i] = is_rook ?
            calculate_rook_moves_slow(square, occupancies[i]) :
            calculate_bishop_moves_slow(square, occupancies[i]);
    }

    std::random_device rd;
    std::mt19937_64 gen(rd());
    std::uniform_int_distribution<uint64_t> distrib;

    uint8_t relevant_bits = std::popcount(mask);
    while (true) {
        uint64_t random_try = distrib(gen) & distrib(gen) & distrib(gen);
        uint64_t move_table[1<<relevant_bits];
        for (int i = 0; i < (1<<relevant_bits); i++) {
            move_table[i] = ~(uint64_t)0;
        }

        bool success = true;
        for (int j = 0; j < occupancies.size(); j++) {
            uint64_t key = (occupancies[j] * random_try) >> (64-relevant_bits);

            if ((move_table[key]!=~(uint64_t)0) && (move_table[key] != legal_moves[j])) {
                success = false;
                break;
            }

            move_table[key] = legal_moves[j];
        }

        if (success) {
            return MagicBitboard(random_try, relevant_bits, offset);
        }
    }
}

void MoveGenerator::precompute_rook_moves() {
    std::filesystem::path magic_bitboard_file_path = std::filesystem::temp_directory_path();
    magic_bitboard_file_path.append("fih_magic_numbers_rooks.csv");

    if (std::filesystem::exists(magic_bitboard_file_path)) {
        std::ifstream magic_bitboard_file(magic_bitboard_file_path);

        std::string line;
        while (std::getline(magic_bitboard_file, line)) {
            std::vector<std::string> split_line;
            size_t start = 0;
            size_t end = line.find(',');
            while (end != std::string::npos) {
                split_line.push_back(line.substr(start, end - start));
                start = end + 1;
                end = line.find(',', start);
            }
            split_line.push_back(line.substr(start));

            int square = std::stoi(split_line[0]);
            MagicBitboard magic(
                std::stoull(split_line[1]),
                std::stoul(split_line[2]),
                std::stoi(split_line[3])
            );

            rook_magic_bitboards[square] = magic;
            uint64_t blockers_mask = rook_blocker_masks[square];
            for (uint64_t occupancy : generate_all_occupancies(blockers_mask)) {
                uint64_t move_index = ((occupancy * magic.bitboard) >> (64-magic.relevant_bits)) + magic.offset;
                uint64_t move = calculate_rook_moves_slow(square, occupancy);
                rook_moves[move_index] = move;
            }
        }
        magic_bitboard_file.close();
        return;
    }

    int offset = 0;
    for (int square = 0; square < 64; square++) {

        MagicBitboard magic = calculate_magic(square, true, offset);
        uint64_t blockers_mask = rook_blocker_masks[square];

        for (uint64_t occupancy : generate_all_occupancies(blockers_mask)) {
            uint64_t move_index = ((occupancy * magic.bitboard) >> (64-magic.relevant_bits)) + magic.offset;
            uint64_t move = calculate_rook_moves_slow(square, occupancy);
            rook_moves[move_index] = move;
        }

        rook_magic_bitboards[square] = magic;
        int size = 1 << std::popcount(blockers_mask);
        offset += size;
    }

    std::ofstream magic_bitboard_file(magic_bitboard_file_path);
    for (int i = 0; i < 64; i++) {
        MagicBitboard magic = rook_magic_bitboards[i];
        magic_bitboard_file << i << ',' << magic.bitboard << ',' << (int)magic.relevant_bits << ',' << magic.offset << std::endl;
    }
    magic_bitboard_file.close();
}

void MoveGenerator::precompute_bishop_moves() {
    std::filesystem::path magic_bitboard_file_path = std::filesystem::temp_directory_path();
    magic_bitboard_file_path.append("fih_magic_numbers_bishops.csv");

    if (std::filesystem::exists(magic_bitboard_file_path)) {
        std::ifstream magic_bitboard_file(magic_bitboard_file_path);

        std::string line;
        while (std::getline(magic_bitboard_file, line)) {
            std::vector<std::string> split_line;
            size_t start = 0;
            size_t end = line.find(',');
            while (end != std::string::npos) {
                split_line.push_back(line.substr(start, end - start));
                start = end + 1;
                end = line.find(',', start);
            }
            split_line.push_back(line.substr(start));

            int square = std::stoi(split_line[0]);
            MagicBitboard magic(
                std::stoull(split_line[1]),
                std::stoul(split_line[2]),
                std::stoi(split_line[3])
            );

            bishop_magic_bitboards[square] = magic;
            uint64_t blockers_mask = bishop_blockers_masks[square];
            for (uint64_t occupancy : generate_all_occupancies(blockers_mask)) {
                uint64_t move_index = ((occupancy * magic.bitboard) >> (64-magic.relevant_bits)) + magic.offset;
                uint64_t move = calculate_bishop_moves_slow(square, occupancy);
                bishop_moves[move_index] = move;
            }
        }
        magic_bitboard_file.close();
        return;
    }

    int offset = 0;
    for (int square = 0; square < 64; square++) {

        MagicBitboard magic = calculate_magic(square, false, offset);
        uint64_t blockers_mask = bishop_blockers_masks[square];

        for (uint64_t occupancy : generate_all_occupancies(blockers_mask)) {
            uint64_t move_index = ((occupancy * magic.bitboard) >> (64-magic.relevant_bits)) + magic.offset;
            uint64_t move = calculate_bishop_moves_slow(square, occupancy);
            bishop_moves[move_index] = move;
        }

        bishop_magic_bitboards[square] = magic;
        int size = 1 << std::popcount(blockers_mask);
        offset += size;
    }

    std::ofstream magic_bitboard_file(magic_bitboard_file_path);
    for (int i = 0; i < 64; i++) {
        MagicBitboard magic = bishop_magic_bitboards[i];
        magic_bitboard_file << i << ',' << magic.bitboard << ',' << (int)magic.relevant_bits << ',' << magic.offset << std::endl;
    }
    magic_bitboard_file.close();
}

uint64_t MoveGenerator::get_pseudo_legal_king_moves(uint8_t square, Game game) const {
    uint64_t blockers = game.turn ?
        game.white : game.black;

    uint64_t move_mask = king_moves[square];

    uint8_t castling_bit_offset = game.turn ? 2 : 0;
    bool queenside_castle_right = game.castling & (1 << castling_bit_offset);
    bool kingside_castle_right = game.castling & (1 << (castling_bit_offset+1));

    if (kingside_castle_right || queenside_castle_right) {
        uint64_t queenside_mask = 14;
        uint64_t kingside_mask = 96;
        if (!game.turn) {
            queenside_mask = queenside_mask << 56;
            kingside_mask = kingside_mask << 56;
        }
        uint64_t all_pieces = game.white | game.black;

        if (queenside_castle_right && ((queenside_mask & all_pieces) == 0)) {
            uint64_t queenside_castle_pass_square_index = game.turn ? 3 : 59;
            if (get_attackers(game, queenside_castle_pass_square_index, !game.turn)) {
                move_mask &= ~((uint64_t)1 << queenside_castle_pass_square_index);
            }

            else {
                uint64_t queenside_castle_square = game.turn ? 4 : 288230376151711744;
                move_mask |= queenside_castle_square;
            }
        }

        if (kingside_castle_right && ((kingside_mask & all_pieces) == 0)) {
            uint64_t kingside_castle_pass_square_index = game.turn ? 5 : 61;
            if (get_attackers(game, kingside_castle_pass_square_index, !game.turn)) {
                move_mask &= ~((uint64_t)1 << kingside_castle_pass_square_index);
            }

            else {
                uint64_t kingside_castle_square = game.turn ? 64 : 4611686018427387904;
                move_mask |= kingside_castle_square;
            }
        }
    }

    return move_mask & ~blockers;
}

uint64_t MoveGenerator::get_pseudo_legal_knight_moves(uint8_t square, uint64_t blockers) const {
    return knight_moves[square] & ~blockers;
}

uint64_t MoveGenerator::get_pseudo_legal_pawn_moves(uint8_t square, uint64_t own_pieces, uint64_t opponent_pieces, bool colour, int en_passsant) const {
    uint64_t square_location = (uint64_t)1 << square;

    uint64_t first_push = colour ?
        square_location << 8 :
        square_location >> 8;

    uint64_t all_pieces = own_pieces | opponent_pieces;

    first_push &= ~all_pieces;

    uint64_t second_push = colour ?
        first_push << 8 :
        first_push >> 8;

    uint64_t second_push_rank = colour ?
        (uint64_t)255 << (3*8) :
        (uint64_t)255 << (4*8);

    uint64_t movement = first_push | (second_push & second_push_rank & ~all_pieces);

    uint64_t capture_mask = colour ?
        white_pawn_captures[square] :
        black_pawn_captures[square];

    if (en_passsant != -1) {
        opponent_pieces |= (uint64_t)1 << en_passsant;
    }

    return movement | (capture_mask & opponent_pieces);
}

uint64_t MoveGenerator::get_pseudo_legal_rook_moves(uint8_t square, uint64_t own_pieces, uint64_t opponent_pieces) const {
    uint64_t relevant_blockers = (own_pieces | opponent_pieces) & rook_blocker_masks[square];

    MagicBitboard magic = rook_magic_bitboards[square];
    uint64_t key = ((relevant_blockers * magic.bitboard) >> (64 - magic.relevant_bits)) + magic.offset;
    uint64_t moves = rook_moves[key];

    return moves & ~own_pieces;
}

uint64_t MoveGenerator::get_pseudo_legal_bishop_moves(uint8_t square, uint64_t own_pieces, uint64_t opponent_pieces) const {
    uint64_t relevant_blockers = (own_pieces | opponent_pieces) & bishop_blockers_masks[square];

    MagicBitboard magic = bishop_magic_bitboards[square];
    uint64_t key = ((relevant_blockers * magic.bitboard) >> (64 - magic.relevant_bits)) + magic.offset;
    uint64_t moves = bishop_moves[key];

    return moves & ~own_pieces;
}

uint64_t MoveGenerator::get_pseudo_legal_queen_moves(uint8_t square, uint64_t own_pieces, uint64_t opponent_pieces) const {
    return get_pseudo_legal_rook_moves(square, own_pieces, opponent_pieces) | get_pseudo_legal_bishop_moves(square, own_pieces, opponent_pieces);
}

uint64_t MoveGenerator::get_pseudo_legal_moves(Game game, Piece piece, uint8_t square) const {
    bool colour = game.get_piece_colour(square);

    uint64_t own_pieces = colour ?
            game.white : game.black;

    uint64_t opponent_pieces = colour ?
        game.black : game.white;

    switch (piece) {
        case PAWN:
            return get_pseudo_legal_pawn_moves(square, own_pieces, opponent_pieces, colour, game.en_passant);
        case KNIGHT:
            return get_pseudo_legal_knight_moves(square, own_pieces);
        case BISHOP:
            return get_pseudo_legal_bishop_moves(square, own_pieces, opponent_pieces);
        case ROOK:
            return get_pseudo_legal_rook_moves(square, own_pieces, opponent_pieces);
        case QUEEN:
            return get_pseudo_legal_queen_moves(square, own_pieces, opponent_pieces);
        case KING:
            return get_pseudo_legal_king_moves(square, game);
    }

    return 0;
}

std::vector<Move> MoveGenerator::generate_moves(Game& game) const {
    std::vector<Move> moves;

    bool king_in_check = false;

    uint64_t check_block_mask = ~0;
    uint64_t pinning_masks[64];
    memset(pinning_masks, 0xff, sizeof(pinning_masks));

    uint64_t own_bitboard = game.turn ? game.white : game.black;
    uint64_t opponent_bitboard = game.turn ? game.black : game.white;
    for (Piece piece : {KING, PAWN, KNIGHT, BISHOP, ROOK, QUEEN}) {
        uint64_t piece_bitboard = game.get_piece_bitboard(piece) & own_bitboard;

        while (piece_bitboard != 0) {
            uint8_t from_square = std::countr_zero(piece_bitboard);
            uint64_t piece_moves = get_pseudo_legal_moves(game, piece, from_square) & check_block_mask & pinning_masks[from_square];

            while (piece_moves != 0) {
                uint8_t to_square = std::countr_zero(piece_moves);
                uint64_t to_square_mask = (uint64_t)1 << to_square;

                uint16_t move_score = 10;
                if (to_square_mask & opponent_bitboard) {
                    move_score+=100;
                }

                switch (piece) {
                    case KING: {
                        move_score -= 10;
                        if (!get_attackers(game, to_square, !game.turn, true)) {
                            Move move(from_square, to_square, piece, -1, move_score);
                            moves.push_back(move);
                        }
                        break;
                    }

                    case PAWN: {
                        uint64_t promotion_rank = game.turn ?
                            (uint64_t)255 << (7*8) :
                            (uint64_t)255 << (0*8);

                        if (to_square_mask & promotion_rank) {
                            Piece promotion_pieces[] = {QUEEN, KNIGHT, ROOK, BISHOP};
                            int promotion_scores[] = {2000, 95, 50, 50};

                            for (int i = 0; i < 4; i++) {
                                Move move(from_square, to_square, piece, promotion_pieces[i], move_score+promotion_scores[i]);
                                moves.push_back(move);
                            }

                        } else {
                            Move move(from_square, to_square, piece, -1, move_score);
                            moves.push_back(move);
                        }
                        break;
                    }

                    default: {
                        Move move(from_square, to_square, piece, -1, move_score);
                        moves.push_back(move);
                        break;
                    }
                }

                piece_moves &= piece_moves-1;
            }

            if (piece == KING) {
                uint64_t king_attackers = get_attackers(game, from_square, !game.turn);
                if (std::popcount(king_attackers) == 1) {
                    king_in_check = true;
                    check_block_mask = 0;
                    while (king_attackers != 0) {
                        uint8_t attacker_square = std::countr_zero(king_attackers);
                        check_block_mask |= rays[from_square][attacker_square] | ((uint64_t)1 << attacker_square);
                        king_attackers &= king_attackers-1;
                    }
                } else if (std::popcount(king_attackers) > 1) {
                    king_in_check = true;
                    game.game_state = get_game_state(moves.empty(), king_in_check);
                    return moves;
                }

                uint64_t opponent_sliders = opponent_bitboard & (game.get_piece_bitboard(BISHOP) | game.get_piece_bitboard(ROOK) | game.get_piece_bitboard(QUEEN));
                if (game.en_passant != -1) {
                    uint64_t en_passant_rank = game.turn ?
                        (uint64_t)255 << (4*8) : (uint64_t)255 << (3*8);

                    if (en_passant_rank & game.get_piece_bitboard(KING) & own_bitboard) {
                        opponent_bitboard &= game.turn ?
                            ~((uint64_t)1 << (game.en_passant-8)) : ~((uint64_t)1 << (game.en_passant+8));
                    }
                }

                uint64_t potential_slider_attackers = get_potential_sliding_attackers(from_square, opponent_bitboard, opponent_sliders);
                while (potential_slider_attackers != 0) {
                    uint8_t potential_attacker_square = std::countr_zero(potential_slider_attackers);

                    uint64_t pin_ray = rays[from_square][potential_attacker_square];
                    uint64_t potential_pinned_pieces = own_bitboard & pin_ray;
                    if (std::popcount(potential_pinned_pieces) == 1) {
                        uint8_t pinned_piece_index = std::countr_zero(potential_pinned_pieces);
                        pinning_masks[pinned_piece_index] = pin_ray;
                    }

                    potential_slider_attackers &= potential_slider_attackers-1;
                }
            }

            piece_bitboard &= piece_bitboard-1;
        }
    }

    game.game_state = get_game_state(moves.empty(), king_in_check);
    return moves;
}

GameState MoveGenerator::get_game_state(bool moves_empty, bool in_check) {
    if (in_check && moves_empty) {
        return CHECKMATE;
    }
    else if (!in_check && moves_empty) {
        return DRAW;
    }
    else if (in_check) {
        return CHECK;
    }
    else {
        return ACTIVE;
    }
}

uint64_t MoveGenerator::get_pseudo_controlled_squares(Game &game, bool colour) const {
    uint64_t control = 0;

    uint64_t own_bitboard = colour ? game.white : game.black;
    for (Piece piece : {KING, PAWN, KNIGHT, BISHOP, ROOK, QUEEN}) {
        uint64_t piece_bitboard = game.get_piece_bitboard(piece) & own_bitboard;

        while (piece_bitboard != 0) {
            uint8_t square = std::countr_zero(piece_bitboard);

            control |= get_pseudo_legal_moves(game, piece, square);

            piece_bitboard &= piece_bitboard-1;
        }
    }

    return control;
}

/*
 * Every move (except King moves): +10 Score
 * Capture: +100
 * Promotion:
 *  Queen: +2000
 *  Knight: +95
 *  Rook, Bishop: +50
 * Transposition Table best move: +4000
 *
 * Planned:
 *  Check: +1000
 *  Capture score different depending on value
*/
