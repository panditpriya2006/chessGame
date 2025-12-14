
# Updated minimum version to suppress warnings
CMAKE_MINIMUM_REQUIRED(VERSION 2.5)

# Simple project declaration
PROJECT(final-project-nmph)

include_directories(include)

# Enable testing
enable_testing()

# Modern SFML detection (Homebrew compatible)
FIND_PACKAGE(SFML 2.5 COMPONENTS Graphics Window System REQUIRED)

# Add Google Test subdirectory
add_subdirectory(googletest)

# Main chess executable
ADD_EXECUTABLE(chess
    src/main.cpp
    src/Board.cpp
    src/Piece.cpp
    src/Game.cpp
    src/Player.cpp
)

# Link libraries for main executable
TARGET_LINK_LIBRARIES(chess
    SFML::Graphics
    SFML::Window
    SFML::System
)

# Test executable
ADD_EXECUTABLE(chess_tests
    tests/test_chess.cpp
    src/Board.cpp
    src/Piece.cpp
    src/Game.cpp
    src/Player.cpp
)

# Link libraries for tests
TARGET_LINK_LIBRARIES(chess_tests
    gtest_main
    gtest
    SFML::Graphics
    SFML::Window
    SFML::System
)

# Register the test with CTest
add_test(NAME ChessUnitTests COMMAND chess_tests)

# Asset handling for main executable
ADD_CUSTOM_COMMAND(TARGET chess POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/images
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/images/figures.png
        ${CMAKE_SOURCE_DIR}/images/board0.png
        ${CMAKE_BINARY_DIR}/images/
)

# Copy assets for tests too
ADD_CUSTOM_COMMAND(TARGET chess_tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/images
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/images/figures.png
        ${CMAKE_SOURCE_DIR}/images/board0.png
        ${CMAKE_BINARY_DIR}/images/
)
