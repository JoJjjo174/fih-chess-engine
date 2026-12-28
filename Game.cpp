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

    initialize_piece_array();
    zobrist_hash = initialize_zobrist_hash();
}

Game::Game(uint64_t zobrist_hash, uint64_t white, uint64_t black, uint64_t pawns, uint64_t bishops, uint64_t knights, uint64_t rooks, uint64_t queens, uint64_t kings, bool turn, uint8_t castling, int en_passant, uint16_t hmoves_capture_pawn, uint16_t turn_number) {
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
    this->zobrist_hash = zobrist_hash;

    initialize_piece_array();
}

Piece Game::get_piece(uint8_t square) {
    return pieces[square];
}

bool Game::get_piece_colour(uint8_t square) {
    return piece_colours[square];
}

void Game::initialize_piece_array() {
    for (int i = 0; i < 64; i++) {
        pieces[i] = EMPTY;
    }
    for (Piece piece : {PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING}) {
        uint64_t bitboard = piece_bitboards[piece];
        while (bitboard != 0) {
            uint8_t square = std::countr_zero(bitboard);
            uint64_t square_bitboard = (uint64_t)1 << square;
            bool colour = square_bitboard & white;

            pieces[square] = piece;
            piece_colours[square] = colour;

            bitboard &= bitboard-1;
        }
    }
}

uint64_t Game::initialize_zobrist_hash() {
    uint64_t new_zobrist_hash = 0;

    for (uint8_t square = 0; square < 64; square++) {
        Piece piece = pieces[square];
        if (piece==EMPTY) {
            continue;
        }
        bool colour = piece_colours[square];

        int key_index = get_piece_zobrist_index(square, piece, colour);

        new_zobrist_hash ^= zobrist_keys[key_index];
    }

    if (!turn) {
        new_zobrist_hash ^= zobrist_keys[768];
    }
    if (en_passant != -1) {
        int file = en_passant % 8;
        new_zobrist_hash ^= zobrist_keys[769+file];
    }
    new_zobrist_hash ^= zobrist_keys[777+castling];

    return new_zobrist_hash;
}

int Game::get_piece_zobrist_index(uint8_t square, Piece piece, bool colour) const {
    return square*12 + piece + (colour ? 0 : 6);
}

uint64_t Game::get_piece_bitboard(Piece piece) const {
    return piece_bitboards[piece];
}

void Game::removePiece(uint8_t square) {
    Piece piece = pieces[square];
    bool colour = piece_colours[square];
    uint64_t square_bitboard = (uint64_t)1 << square;
    uint64_t& colour_bitboard = colour ? white : black;
    int zobrist_index = get_piece_zobrist_index(square, piece, colour);

    piece_bitboards[piece] &= ~square_bitboard;
    colour_bitboard &= ~square_bitboard;
    pieces[square] = EMPTY;
    zobrist_hash ^= zobrist_keys[zobrist_index];
}

void Game::setPiece(uint8_t square, Piece piece, bool colour) {
    uint64_t square_bitboard = (uint64_t)1 << square;
    uint64_t& colour_bitboard = colour ? white : black;
    int zobrist_index = get_piece_zobrist_index(square, piece, colour);

    piece_bitboards[piece] |= square_bitboard;
    colour_bitboard |= square_bitboard;
    pieces[square] = piece;
    piece_colours[square] = colour;
    zobrist_hash ^= zobrist_keys[zobrist_index];
}

void Game::initialize_zobrist_keys() {
    std::random_device rd;
    std::mt19937_64 gen(42);
    std::uniform_int_distribution<uint64_t> distrib;

    for (int i = 0; i < 793; i++) {
        zobrist_keys[i] = distrib(gen);
    }
}

std::string Game::get_fen() const {
    std::string fen_string;

    // Pieces
    int empty = 0;
    for (int rank = 7; rank >= 0; rank--) {
        for (int file = 0; file < 8; file++) {
            int square_index = rank*8 + file;
            if (pieces[square_index] == EMPTY) {
                empty++;
                continue;
            }

            if (empty != 0) {
                fen_string += '0' + empty;
                empty = 0;
            }
            fen_string += get_piece_char(square_index);
        }
        if (empty != 0) {
            fen_string += '0' + empty;
            empty = 0;
        }

        if (rank != 0) {
            fen_string += '/';
        }
    }

    fen_string += ' ';

    // Turn
    fen_string += turn ? 'w' : 'b';
    fen_string += ' ';

    // Castling
    if (castling == 0) {
        fen_string += '-';

    } else {
        if (castling & (1<<3)) {
            fen_string += 'K';
        }
        if (castling & (1<<2)) {
            fen_string += 'Q';
        }
        if (castling & (1<<1)) {
            fen_string += 'k';
        }
        if (castling & 1) {
            fen_string += 'q';
        }
    }

    fen_string += ' ';

    // En Passant
    if (en_passant == -1) {
        fen_string += '-';

    } else {
        uint8_t en_passant_rank = en_passant / 8;
        uint8_t en_passant_file = en_passant % 8;

        fen_string += en_passant_file+97;
        fen_string += '1'+en_passant_rank;
    }

    fen_string += ' ';

    // Half moves since capture or pawn  move
    fen_string += std::to_string(hmoves_capture_pawn);
    fen_string += ' ';

    // Move number
    fen_string += std::to_string(turn_number);

    return fen_string;
}

void Game::print() {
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
    std::cout << "Fen: " << get_fen() << std::endl;
    std::cout << "Hash:     " << std::hex << zobrist_hash << std::dec << std::endl;
    std::cout << "New Hash: " << std::hex << initialize_zobrist_hash() << std::dec << std::endl;
    std::cout << "En Passant: " << en_passant << std::endl;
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

    uint64_t& opponent = turn ?
        black : white;

    removePiece(move.from);

    bool capture = false;
    if (to_mask & opponent) {
        capture = true;
        removePiece(move.to);
    }

    // En passant capturing
    else if ((move.piece == PAWN) && (move.to == en_passant)) {
        capture = true;

        uint8_t en_passant_square = turn ?
            move.to - 8 : move.to + 8;
        removePiece(en_passant_square);
    }

    Piece to_piece = move.promotion == -1 ?
        move.piece : (Piece)move.promotion;
    setPiece(move.to, to_piece, turn);

    if (capture && (move.piece == KING)) {
        zobrist_hash ^= zobrist_keys[777+castling];

        uint8_t castling_bit_offset = turn ? 2 : 0;
        castling &= ~(3 << castling_bit_offset); // clear both castling rights for a colour

        zobrist_hash ^= zobrist_keys[777+castling];
    }

    if (!capture && move.piece == KING) {
        uint8_t queenside_castle_square = turn ? 2 : 58;
        uint8_t kingside_castle_square = turn ? 6 : 62;

        uint8_t castling_bit_offset = turn ? 2 : 0;
        bool queenside_castle_right = castling & (1 << castling_bit_offset);
        bool kingside_castle_right = castling & (1 << (castling_bit_offset+1));

        zobrist_hash ^= zobrist_keys[777+castling];
        castling &= ~(3 << castling_bit_offset); // clear both castling rights for a colour
        zobrist_hash ^= zobrist_keys[777+castling];

        if (queenside_castle_right && move.to == queenside_castle_square) {
            uint64_t rook_from_square = turn ?
                0 : 56;
            removePiece(rook_from_square);

            uint64_t rook_to_square = turn ?
                3 : 59;
            setPiece(rook_to_square, ROOK, turn);
        }

        else if (kingside_castle_right && move.to == kingside_castle_square) {
            uint64_t rook_from_square = turn ?
                7 : 63;
            removePiece(rook_from_square);

            uint64_t rook_to_square = turn ?
                5 : 61;
            setPiece(rook_to_square, ROOK, turn);
        }
    }

    if (move.piece == ROOK) {
        uint64_t queenside_rook_mask = turn ?
                1 : 72057594037927936;
        uint64_t kingside_rook_mask = turn ?
                128 : 9223372036854775808;

        if (from_mask & queenside_rook_mask) {
            zobrist_hash ^= zobrist_keys[777+castling];

            uint8_t castling_bit_offset = turn ? 2 : 0;
            castling &= ~(1 << castling_bit_offset);

            zobrist_hash ^= zobrist_keys[777+castling];
        }

        else if (from_mask & kingside_rook_mask) {
            zobrist_hash ^= zobrist_keys[777+castling];

            uint8_t castling_bit_offset = turn ? 2 : 0;
            castling &= ~(1 << (castling_bit_offset+1));

            zobrist_hash ^= zobrist_keys[777+castling];
        }
    }

    // Pawn double push
    if (!capture && (move.piece == PAWN)) {
        uint64_t double_push_to_rank = turn ?
            4278190080 : 1095216660480;

        uint64_t double_push_from_rank = turn ?
            65280 : 71776119061217280;

        if ((from_mask & double_push_from_rank) && (to_mask & double_push_to_rank)) {
            if (en_passant != -1) {
                int old_en_passant_file = en_passant % 8;
                zobrist_hash ^= zobrist_keys[769+old_en_passant_file];
            }

            en_passant = turn ?
                move.from + 8 : move.from - 8;

            int new_en_passant_file = en_passant % 8;
            zobrist_hash ^= zobrist_keys[769+new_en_passant_file];

        } else if (en_passant != -1) {
            int en_passant_file = en_passant % 8;
            zobrist_hash ^= zobrist_keys[769+en_passant_file];
            en_passant = -1;
        }

    } else if (en_passant != -1) {
        int en_passant_file = en_passant % 8;
        zobrist_hash ^= zobrist_keys[769+en_passant_file];
        en_passant = -1;
    }

    if (capture) {
        // Remove possible castling right
        switch (move.to) {
            case 0:
                zobrist_hash ^= zobrist_keys[777+castling];
                castling &= ~(1 << 2);
                zobrist_hash ^= zobrist_keys[777+castling];
                break;
            case 7:
                zobrist_hash ^= zobrist_keys[777+castling];
                castling &= ~(1 << 3);
                zobrist_hash ^= zobrist_keys[777+castling];
                break;
            case 56:
                zobrist_hash ^= zobrist_keys[777+castling];
                castling &= ~(1 << 0);
                zobrist_hash ^= zobrist_keys[777+castling];
                break;
            case 63:
                zobrist_hash ^= zobrist_keys[777+castling];
                castling &= ~(1 << 1);
                zobrist_hash ^= zobrist_keys[777+castling];
                break;
        }
    }

    // -------------------------------

    if (!turn) {
        turn_number++;
    }

    turn = !turn;
    zobrist_hash ^= zobrist_keys[768];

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
    new_game.zobrist_hash = zobrist_hash;
    return new_game;
}

uint64_t Game::get_zobrist_hash() {
    return zobrist_hash;
}

Game Game::parse_fen(std::string fen) {
    std::vector<std::string> parts;
    std::istringstream iss(fen);
    std::string token;

    while (iss >> token) {
        parts.push_back(token);
    }

    if (parts.size() != 6) {
        return {};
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
        return {};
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
                    return {};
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
                return {};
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
