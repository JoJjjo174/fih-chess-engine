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


        if (arguments[0] == "quit") {
            break;
        }
        else if (arguments[0] == "ucinewgame") {

        }
        else if (arguments[0] == "isready") {
            std::cout << "readyok" << std::endl;
        }
        else if (arguments[0] == "position") {
            std::string fen = "";
            for (int i = 1; i < 7; i++) {
                if (i != 1) {
                    fen += ' ';
                }
                fen += arguments[i];
            }
            game = Game::parse_fen(fen);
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
