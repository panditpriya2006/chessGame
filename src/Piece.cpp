#include "Piece.hpp"
#include "Board.hpp"

Piece::Piece(Color color, Type type, int x, int y)
    : pieceColor(color), pieceType(type), position(x, y) {
}

Color Piece::getColor() const {
    return pieceColor;
}

Type Piece::getType() const {
    return pieceType;
}

std::pair<int, int> Piece::getPosition() const {
    return position;
}

void Piece::setPosition(int x, int y) {
    position = {x, y};
    sprite.setPosition(x * 56, y * 56);
}

sf::Sprite& Piece::getSprite() {
    return sprite;
}