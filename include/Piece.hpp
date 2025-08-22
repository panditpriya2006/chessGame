#pragma once
#include <SFML/Graphics.hpp>
#include <utility>

class Board;

enum class Color { white, black };
enum class Type { pawn, knight, bishop, rook, queen, king };

class Piece {
protected:
    Color pieceColor;
    Type pieceType;
    std::pair<int, int> position;
    sf::Sprite sprite;

public:
    Piece(Color color, Type type, int x, int y);
    virtual ~Piece() = default;

    Color getColor() const;
    Type getType() const;
    std::pair<int, int> getPosition() const;
    void setPosition(int x, int y);

    virtual bool isValidMove(int toX, int toY, const Board&) const = 0;
    sf::Sprite& getSprite();
    
};