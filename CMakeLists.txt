cmake_minimum_required(VERSION 3.20)
project(connect4_C_project C)

set(CMAKE_C_STANDARD 11)

add_executable(connect4_C_project
        types.h
        boda/board.c              boda/board.h
        boda/game.c               boda/game.h
        kilany/utils.c            kilany/utils.h
        kilany/main.c
        abdelrahman/storage.c     abdelrahman/storage.h
        abdelrahman/leaderboard.c abdelrahman/leaderboard.h
)

target_include_directories(connect4_C_project PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/boda
        ${CMAKE_SOURCE_DIR}/kilany
        ${CMAKE_SOURCE_DIR}/abdelrahman
)