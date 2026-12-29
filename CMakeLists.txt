cmake_minimum_required(VERSION 3.20)
project(connect4_C_project C)

set(CMAKE_C_STANDARD 11)

include_directories(
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/boda
        ${CMAKE_SOURCE_DIR}/kilany
        ${CMAKE_SOURCE_DIR}/abdelrahman
)

add_executable(connect4_C_project
        types.h
        board.c              board.h
        game.c               game.h
        utils.c            utils.h
        main.c
        storage.c     storage.h
        Leaderboard.c leaderboard.h
)