#include <chrono>
#include <filesystem>
#include <iostream>
#include <thread>

#include "Engine.h"
#include "Game.h"
#include "MoveGenerator.h"

MoveGenerator move_generator;
Engine engine(move_generator);
Game game;
std::atomic<bool> interrupt(false);

int main() {
    Game::initialize_zobrist_keys();

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            continue;
        }
        std::vector<std::string> arguments;
        std::istringstream iss(line);
        std::string token;
        while (iss >> token) {
            arguments.push_back(token);
        }


        if (arguments[0] == "uci") {
            std::cout << "id name Fih" << std::endl;
            std::cout << "id author JonathanS" << std::endl;
            std::cout << "uciok" << std::endl;
        }

        else if (arguments[0] == "isready") {
            std::cout << "readyok" << std::endl;
        }

        else if (arguments[0] == "quit") {
            break;
        }

        else if (arguments[0] == "ucinewgame") {

        }

        else if (arguments[0] == "position") {

            int continue_index = 0;
            if (arguments[1] == "startpos") {
                game = Game();
                continue_index = 2;
            }

            else if (arguments[1] == "fen") {
                std::string fen = "";
                for (int i = 2; i < 8; i++) {
                    if (i != 2) {
                        fen += ' ';
                    }
                    fen += arguments[i];
                }
                game = Game::parse_fen(fen);
                continue_index = 8;
            }

            if (arguments.size() > continue_index+1) {
                if (arguments[continue_index] == "moves") {
                    for (int i = continue_index+1; i < arguments.size(); i++) {
                        Move move = Move::from_uci(arguments[i], game.get_piece_bitboard(PAWN), game.get_piece_bitboard(ROOK), game.get_piece_bitboard(KNIGHT), game.get_piece_bitboard(BISHOP), game.get_piece_bitboard(QUEEN));
                        game.apply_move(move);
                    }
                }
            }

        }

        else if (arguments[0] == "go") {
            int depth = 8;
            int time_limit = -1;
            if (arguments.size() >= 2) {
                if (arguments[1] == "depth") {
                    depth = std::stoi(arguments[2]);
                }
                else if (arguments[1] == "infinite") {
                    depth = 999;
                }
                else if (arguments[1] == "movetime") {
                    time_limit = std::stoi(arguments[2]);
                    depth = 999;
                }
            }

            interrupt = false;
            std::thread minimax_thread(&Engine::find_best_move,  &engine, std::ref(game), depth, std::ref(interrupt), time_limit);
            minimax_thread.detach();
        }

        else if (arguments[0] == "stop") {
            interrupt = true;
        }

        else if (arguments[0] == "ponderhit") {
            
        }

        else if (arguments[0] == "d") {
            game.print_board();
        }

        else if (arguments[0] == "hash") {
            std::cout << std::format("{:x}", game.get_zobrist_hash()) << std::endl;
        }
    }

    return 0;
}
