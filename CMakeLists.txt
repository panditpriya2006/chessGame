# Updated minimum version to suppress warnings
CMAKE_MINIMUM_REQUIRED(VERSION 3.10)

# Simple project declaration
PROJECT(final-project-nmph)

include_directories(include)

# Modern SFML detection (Homebrew compatible)
FIND_PACKAGE(SFML 3 COMPONENTS Graphics Window System REQUIRED)

# Main executable - ADD Piece.cpp here ▼
ADD_EXECUTABLE(chess
    src/main.cpp
    src/Board.cpp
    src/Piece.cpp
    src/Game.cpp
    src/Player.cpp
)

# Link libraries (note: component names changed in SFML 3)
TARGET_LINK_LIBRARIES(chess
    SFML::Graphics
    SFML::Window
    SFML::System
)

# Asset handling (teacher's simple style)
ADD_CUSTOM_COMMAND(TARGET chess POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/images
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/images/figures.png
        ${CMAKE_SOURCE_DIR}/images/board.png
        ${CMAKE_BINARY_DIR}/images/
)
