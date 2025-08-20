#include "Board.hpp"
#include <iostream>

Board::Board() {
    initializePieces();
    loadTextures();
}

void Board::initializePieces() {
    grid = {{
        {-1,-2,-3,-4,-5,-3,-2,-1},  // Black pieces
        {-6,-6,-6,-6,-6,-6,-6,-6},  // Black pawns
        {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0},
        {6,6,6,6,6,6,6,6},  // White pawns
        {1,2,3,4,5,3,2,1}   // White pieces
    }};
}

void Board::loadTextures() {
    if (!piecesTexture.loadFromFile("images/figures.png")) {  // Changed to figures.png
        std::cerr << "Error loading pieces texture!" << std::endl;
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (grid[i][j] == 0) continue;
            
            sf::Sprite piece(piecesTexture);
            int type = abs(grid[i][j]) - 1;
            int color = grid[i][j] > 0 ? 1 : 0;
            piece.setTextureRect(sf::IntRect(
                sf::Vector2i(type * SQUARE_SIZE, color * SQUARE_SIZE),
                sf::Vector2i(SQUARE_SIZE, SQUARE_SIZE)
            ));
            piece.setPosition(toCoord(j, i));
            pieceSprites.push_back(piece);
        }
    }
}



void Board::draw(sf::RenderWindow& window) {
    for (auto& piece : pieceSprites) {
        window.draw(piece);
    }
}

sf::Vector2f Board::toCoord(int x, int y) const {
    return sf::Vector2f(x * SQUARE_SIZE, y * SQUARE_SIZE);
}