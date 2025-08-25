#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

enum class PieceType { KING, QUEEN, BISHOP, KNIGHT, ROOK, PAWN, NONE };
enum class PieceColor { WHITE, BLACK, NONE };

class Piece {
private:
    PieceType type;
    PieceColor color;
    sf::Sprite sprite;
    bool hasMoved;

public:
    Piece(PieceType t, PieceColor c, const sf::Texture& texture);
    
    // Getters
    PieceType getType() const { return type; }
    PieceColor getColor() const { return color; }
    bool getHasMoved() const { return hasMoved; }
    sf::Sprite& getSprite() { return sprite; }

    // Movement
    std::vector<sf::Vector2i> getValidMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const;
    void setHasMoved(bool moved) { hasMoved = moved; }
    void setPosition(sf::Vector2f pos) { sprite.setPosition(pos); }

    
    bool isOpponent(Piece* other) const;
    bool isEmpty(Piece* piece) const;

private:
    // Individual movement rules
    std::vector<sf::Vector2i> getPawnMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const;
    std::vector<sf::Vector2i> getRookMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const;
    std::vector<sf::Vector2i> getKnightMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const;
    std::vector<sf::Vector2i> getBishopMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const;
    std::vector<sf::Vector2i> getQueenMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const;
    std::vector<sf::Vector2i> getKingMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const;
};
