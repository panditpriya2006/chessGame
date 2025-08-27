#pragma once
#include <string>
#include <vector>
#include "Piece.hpp"

class Player {
public:
    Player(const std::string& name, PieceColor color);
    std::string getName() const;
    PieceColor getColor() const;
    void addCapturedPiece(PieceType type);
    const std::vector<PieceType>& getCapturedPieces() const;

private:
    std::string name;
    PieceColor color;
    std::vector<PieceType> capturedPieces;
};