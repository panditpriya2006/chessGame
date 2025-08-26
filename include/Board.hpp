#pragma once
#include "../include/Piece.hpp"
#include <SFML/Graphics.hpp>
#include <vector>
#include <memory>

class Board {
private:
    static const int SIZE = 8;
    std::vector<std::vector<std::unique_ptr<Piece>>> pieces;
    sf::Texture piecesTexture;
    
    
    int getPieceTextureIndex(PieceType type) const;

public:
    Board();
    void initializePieces();
    void draw(sf::RenderWindow& window);
    Piece* getPieceAt(sf::Vector2i position) const;
    std::vector<sf::Vector2i> getValidMoves(sf::Vector2i position) const;
    bool movePiece(sf::Vector2i from, sf::Vector2i to);
    bool isValidPosition(sf::Vector2i position) const;
    void promotePawn(sf::Vector2i position, PieceType newType);
};