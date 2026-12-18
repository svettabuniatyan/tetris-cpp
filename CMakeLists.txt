cmake_minimum_required(VERSION 3.16)

project(Tetris LANGUAGES CXX)

option(TETRIS_BUILD_QT "Build the Qt Widgets game" ON)
option(TETRIS_BUILD_CONSOLE "Build the Windows console game" ${WIN32})

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(tetris_core STATIC
    board.cpp board.h
    game.cpp game.h
    gameLogic.cpp gameLogic.h
    input.h
    piece.cpp piece.h
)
target_include_directories(tetris_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

if(TETRIS_BUILD_QT)
    find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

    add_executable(tetris_qt WIN32
        qt/main.cpp
        qt/gameWindow.cpp
        qt/gameWindow.h qt/sky.h
    )
    target_link_libraries(tetris_qt PRIVATE tetris_core Qt${QT_VERSION_MAJOR}::Widgets)
endif()

if(TETRIS_BUILD_CONSOLE)
    if(NOT WIN32)
        message(FATAL_ERROR "The original console game requires Windows.")
    endif()

    add_executable(tetris_console
        main.cpp
        console.cpp console.h
        consoleRun.cpp
        draw.cpp
        input.cpp
    )
    target_link_libraries(tetris_console PRIVATE tetris_core)
endif()
