cmake_minimum_required(VERSION 4.3)
project(fih)


set(CMAKE_CXX_STANDARD 26)

add_executable(fih main.cpp
        Piece.h
        Game.cpp
        Game.h
        Game.cpp
        Move.cpp
        Move.h
        MoveGenerator.cpp
        MoveGenerator.h
        MagicBitboard.h
        Engine.cpp
        Engine.h
        Evaluation.h
        GameState.h
        TranspositionEntry.h
        TTFlag.h
)

target_link_options(fih PRIVATE -static-libgcc -static-libstdc++)
# libwinpthread-1.dll must be added manually
