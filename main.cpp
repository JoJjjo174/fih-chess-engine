#include <chrono>
#include <filesystem>
#include <iostream>

#include "Engine.h"
#include "Game.h"
#include "MoveGenerator.h"

MoveGenerator move_generator;
Engine engine(move_generator);
Game game;

int main() {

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
                        Move move = Move::from_uci(arguments[i], game.pawns, game.rooks, game.knights, game.bishops, game.queens);
                        game.apply_move(move);
                    }
                }
            }

        }

        else if (arguments[0] == "go") {
            engine.minimax(game, 8, -999999, 999999, game.turn, true);
        }

        else if (arguments[0] == "stop") {

        }

        else if (arguments[0] == "ponderhit") {
            
        }
    }

    return 0;
}
