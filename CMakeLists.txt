cmake_minimum_required(VERSION 4.3)
project(fih)


set(CMAKE_CXX_STANDARD 26)

add_executable(fih main.cpp
        Game.cpp
        Game.h
        Game.cpp
        Move.cpp
        Move.h
        MoveGenerator.cpp
        MoveGenerator.h
        magic_bitboard.h
        Piece.h
        Engine.cpp
        Engine.h
        Evaluation.h
        GameState.h
)

target_link_options(fih PRIVATE -static-libgcc -static-libstdc++)
# libwinpthread-1.dll must be added manually
