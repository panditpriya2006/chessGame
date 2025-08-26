#include "../include/Player.hpp"

Player::Player(const std::string& name, PieceColor color)
    : name(name), color(color) {}

std::string Player::getName() const {
    return name;
}

PieceColor Player::getColor() const {
    return color;
}

void Player::addCapturedPiece(PieceType type) {
    capturedPieces.push_back(type);
}

const std::vector<PieceType>& Player::getCapturedPieces() const {
    return capturedPieces;
}