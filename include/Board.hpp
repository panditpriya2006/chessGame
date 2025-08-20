#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <vector>

class Board {
private:
    static const int SIZE = 8;
    static const int SQUARE_SIZE = 56;
    std::array<std::array<int, SIZE>, SIZE> grid;
    sf::Texture piecesTexture;
    std::vector<sf::Sprite> pieceSprites;

public:
    Board();
    void initializePieces();
    void loadTextures();
    void draw(sf::RenderWindow& window);
    sf::Vector2f toCoord(int x, int y) const;
    std::vector<sf::Sprite>& getPieceSprites() { return pieceSprites; }
};