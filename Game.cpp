//
// Created by jonathan on 10/15/26.
//

#include "Game.h"

#include <iostream>
#include <iterator>
#include <random>
#include <sstream>
#include <vector>

Game::Game(uint64_t white, uint64_t black, uint64_t pawns, uint64_t bishops, uint64_t knights, uint64_t rooks, uint64_t queens, uint64_t kings, bool turn, uint8_t castling, int en_passant, uint16_t hmoves_capture_pawn, uint16_t turn_number) {
    piece_bitboards[PAWN] = pawns;
    piece_bitboards[BISHOP] = bishops;
    piece_bitboards[KNIGHT] = knights;
    piece_bitboards[ROOK] = rooks;
    piece_bitboards[QUEEN] = queens;
    piece_bitboards[KING] = kings;

    this->white = white;
    this->black = black;
    this->turn = turn;
    this->castling = castling;
    this->en_passant = en_passant;
    this->hmoves_capture_pawn = hmoves_capture_pawn;
    this->turn_number = turn_number;
    game_state = UNKNOWN;
}

uint64_t Game::get_piece_bitboard(Piece piece) const {
    return piece_bitboards[piece];
}

void Game::initialize_zobrist_keys() {
    std::random_device rd;
    std::mt19937_64 gen(42);
    std::uniform_int_distribution<uint64_t> distrib;

    for (int i = 0; i < 793; i++) {
        zobrist_keys[i] = distrib(gen);
    }
}

void Game::print_board() {
    for (int rank = 7; rank >= 0; rank--) {
        for (int i = 0; i < 8; i++) {
            std::cout << "+---";
        }
        std::cout << '+' << std::endl;

        for (int file = 0; file < 8; file++) {
            uint8_t square = 8*rank+file;
            std::cout << '|';
            std::cout << ' ' << get_piece_char(square) << ' ';

        }
        std::cout << "| " << rank+1 << std::endl;
    }
    for (int i = 0; i < 8; i++) {
        std::cout << "+---";
    }
    std::cout << '+' << std::endl << "  ";
    for (char file = 'A'; file <= 'H'; file++) {
        std::cout << file << "   ";
    }
    std::cout << std::endl;
}

char Game::get_piece_char(uint8_t square) const {
    uint64_t square_mask = (uint64_t)1 << square;
    char piece;
    if (square_mask & piece_bitboards[PAWN]) {
        piece = 'P';
    }
    else if (square_mask & piece_bitboards[ROOK]) {
        piece = 'R';
    }
    else if (square_mask & piece_bitboards[KNIGHT]) {
        piece = 'N';
    }
    else if (square_mask & piece_bitboards[BISHOP]) {
        piece = 'B';
    }
    else if (square_mask & piece_bitboards[QUEEN]) {
        piece = 'Q';
    }
    else if (square_mask & piece_bitboards[KING]) {
        piece = 'K';
    } else {
        return ' ';
    }

    if (black & square_mask) {
        piece += 32;
    }

    return piece;
}

void Game::apply_move(const Move move) {
    uint64_t from_mask = (uint64_t)1 << move.from;
    uint64_t to_mask = (uint64_t)1 << move.to;

    uint64_t& own = turn ?
        white : black;

    uint64_t& opponent = turn ?
        black : white;

    own &= ~from_mask;
    own |= to_mask;

    switch (move.piece) {
        case PAWN:
            piece_bitboards[PAWN] &= ~from_mask;
            break;
        case BISHOP:
            piece_bitboards[BISHOP] &= ~from_mask;
            break;
        case KNIGHT:
            piece_bitboards[KNIGHT] &= ~from_mask;
            break;
        case ROOK:
            piece_bitboards[ROOK] &= ~from_mask;
            break;
        case QUEEN:
            piece_bitboards[QUEEN] &= ~from_mask;
            break;
        case KING:
            piece_bitboards[KING] &= ~from_mask;
            break;
    }

    bool capture = false;
    if (to_mask & opponent) {
        capture = true;

        opponent &= ~to_mask;
        piece_bitboards[PAWN] &= ~to_mask;
        piece_bitboards[BISHOP] &= ~to_mask;
        piece_bitboards[KNIGHT] &= ~to_mask;
        piece_bitboards[ROOK] &= ~to_mask;
        piece_bitboards[QUEEN] &= ~to_mask;
    }

    else if ((move.piece == PAWN) && (move.to == en_passant)) {
        capture = true;

        uint64_t en_passant_mask = turn ?
            to_mask >> 8 : to_mask << 8;

        opponent &= ~en_passant_mask;
        piece_bitboards[PAWN] &= ~en_passant_mask;
    }

    Piece to_piece = move.promotion == -1 ?
        move.piece : (Piece)move.promotion;

    switch (to_piece) {
        case PAWN:
            piece_bitboards[PAWN] |= to_mask;
            break;
        case BISHOP:
            piece_bitboards[BISHOP] |= to_mask;
            break;
        case KNIGHT:
            piece_bitboards[KNIGHT] |= to_mask;
            break;
        case ROOK:
            piece_bitboards[ROOK] |= to_mask;
            break;
        case QUEEN:
            piece_bitboards[QUEEN] |= to_mask;
            break;
        case KING:
            piece_bitboards[KING] |= to_mask;
            break;
    }

    if (!capture && move.piece == KING) {
        uint64_t queenside_castle_square = turn ? 4 : 288230376151711744;
        uint64_t kingside_castle_square = turn ? 64 : 4611686018427387904;

        uint8_t castling_bit_offset = turn ? 2 : 0;
        bool queenside_castle_right = castling & (1 << castling_bit_offset);
        bool kingside_castle_right = castling & (1 << (castling_bit_offset+1));

        if (queenside_castle_right && (to_mask & queenside_castle_square)) {
            uint64_t rook_mask = turn ?
                1 : 72057594037927936;
            own &= ~rook_mask;
            piece_bitboards[ROOK] &= ~rook_mask;

            uint64_t rook_to_mask = turn ?
                8 : 576460752303423488;
            own |= rook_to_mask;
            piece_bitboards[ROOK] |= rook_to_mask;
        }

        else if (kingside_castle_right && (to_mask & kingside_castle_square)) {
            uint64_t rook_mask = turn ?
                128 : 9223372036854775808;
            own &= ~rook_mask;
            piece_bitboards[ROOK] &= ~rook_mask;

            uint64_t rook_to_mask = turn ?
                32 : 2305843009213693952;
            own |= rook_to_mask;
            piece_bitboards[ROOK] |= rook_to_mask;
        }

        castling &= ~(3 << castling_bit_offset); // clear both castling rights for a colour
    }

    if (move.piece == ROOK) {
        uint64_t queenside_rook_mask = turn ?
                1 : 72057594037927936;
        uint64_t kingside_rook_mask = turn ?
                128 : 9223372036854775808;

        if (from_mask & queenside_rook_mask) {
            uint8_t castling_bit_offset = turn ? 2 : 0;
            castling &= ~(1 << castling_bit_offset);
        }

        else if (from_mask & kingside_rook_mask) {
            uint8_t castling_bit_offset = turn ? 2 : 0;
            castling &= ~(1 << (castling_bit_offset+1));
        }
    }

    // -------------------------------

    if (!turn) {
        turn_number++;
    }

    turn = !turn;

    if ((move.piece != PAWN) && !capture) {
        hmoves_capture_pawn++;
    } else {
        hmoves_capture_pawn = 0;
    }

    game_state = UNKNOWN;
}

Game Game::clone() const {
    Game new_game(white,
        black,
        piece_bitboards[PAWN],
        piece_bitboards[BISHOP],
        piece_bitboards[KNIGHT],
        piece_bitboards[ROOK],
        piece_bitboards[QUEEN],
        piece_bitboards[KING],
        turn,
        castling,
        en_passant,
        hmoves_capture_pawn,
        turn_number
    );
    return new_game;
}

uint64_t Game::get_zobrist_hash() {
    uint64_t hash = 0;

    for (Piece piece : {PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING}) {
        uint64_t bitboard = piece_bitboards[piece];

        while (bitboard != 0) {
            uint8_t square = std::countr_zero(bitboard);
            uint64_t square_bitboard = (uint64_t)1 << square;
            bool colour = square_bitboard & white;
            int key_index =
                square*12
                + piece
                + (colour ? 0 : 6);

            hash ^= zobrist_keys[key_index];

            bitboard &= bitboard-1;
        }
    }
    if (!turn) {
        hash ^= zobrist_keys[768];
    }
    if (en_passant != -1) {
        int file = en_passant % 8;
        hash ^= zobrist_keys[769+file];
    }
    hash ^= zobrist_keys[777+castling];

    return hash;
}

Game Game::parse_fen(std::string fen) {
    std::vector<std::string> parts;
    std::istringstream iss(fen);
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
                file_i += piece_char - '0';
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
