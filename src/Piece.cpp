#include "../include/Piece.hpp"
#include <vector>



Piece::Piece(PieceType t, PieceColor c, const sf::Texture& texture) 
    : type(t), color(c), sprite(texture), hasMoved(false) {
    }

bool Piece::isOpponent(Piece* other) const {
    if (!other || other->getType() == PieceType::NONE) return false;
    return color != other->getColor();
}

bool Piece::isEmpty(Piece* piece) const {
    return piece == nullptr || piece->getType() == PieceType::NONE;
}

std::vector<sf::Vector2i> Piece::getValidMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const {
    switch (type) {
        case PieceType::PAWN: return getPawnMoves(board, position);
        case PieceType::ROOK: return getRookMoves(board, position);
        case PieceType::KNIGHT: return getKnightMoves(board, position);
        case PieceType::BISHOP: return getBishopMoves(board, position);
        case PieceType::QUEEN: return getQueenMoves(board, position);
        case PieceType::KING: return getKingMoves(board, position);
        default: return {};
    }
}

// Pawn Movement (Issue #9)
std::vector<sf::Vector2i> Piece::getPawnMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const {
    std::vector<sf::Vector2i> moves;
    int direction = (color == PieceColor::WHITE) ? -1 : 1;
    
    // Forward move
    int newY = position.y + direction;
    if (newY >= 0 && newY < 8) {
        if (isEmpty(board[newY][position.x])) {
            moves.emplace_back(position.x, newY);
            
            // Double move from starting position
            if (!hasMoved && isEmpty(board[newY + direction][position.x])) {
                moves.emplace_back(position.x, newY + direction);
            }
        }
    }

    // Captures (diagonal)
    for (int dx : {-1, 1}) {
        int newX = position.x + dx;
        int newY = position.y + direction;
        
        if (newX >= 0 && newX < 8 && newY >= 0 && newY < 8) {
            Piece* target = board[newY][newX];
            if (target && isOpponent(target)) {
                moves.emplace_back(newX, newY);
            }
        }
    }

    return moves;
}

// Rook Movement
std::vector<sf::Vector2i> Piece::getRookMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const {
    std::vector<sf::Vector2i> moves;
    std::vector<sf::Vector2i> directions = {{1,0}, {-1,0}, {0,1}, {0,-1}};
    
    for (auto& dir : directions) {
        for (int i = 1; i < 8; i++) {
            int newX = position.x + i * dir.x;
            int newY = position.y + i * dir.y;
            
            if (newX < 0 || newX >= 8 || newY < 0 || newY >= 8) break;
            
            Piece* target = board[newY][newX];
            if (isEmpty(target)) {
                moves.emplace_back(newX, newY);
            } else if (isOpponent(target)) {
                moves.emplace_back(newX, newY);
                break;
            } else {
                break; // Own piece blocks
            }
        }
    }
    return moves;
}

// Knight Movement
std::vector<sf::Vector2i> Piece::getKnightMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const {
    std::vector<sf::Vector2i> moves;
    std::vector<sf::Vector2i> knightMoves = {
        {2,1}, {2,-1}, {-2,1}, {-2,-1},
        {1,2}, {1,-2}, {-1,2}, {-1,-2}
    };
    
    for (auto& move : knightMoves) {
        int newX = position.x + move.x;
        int newY = position.y + move.y;
        
        if (newX >= 0 && newX < 8 && newY >= 0 && newY < 8) {
            Piece* target = board[newY][newX];
            if (isEmpty(target) || isOpponent(target)) {
                moves.emplace_back(newX, newY);
            }
        }
    }
    return moves;
}

// Bishop Movement
std::vector<sf::Vector2i> Piece::getBishopMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const {
    std::vector<sf::Vector2i> moves;
    std::vector<sf::Vector2i> directions = {{1,1}, {1,-1}, {-1,1}, {-1,-1}};
    
    for (auto& dir : directions) {
        for (int i = 1; i < 8; i++) {
            int newX = position.x + i * dir.x;
            int newY = position.y + i * dir.y;
            
            if (newX < 0 || newX >= 8 || newY < 0 || newY >= 8) break;
            
            Piece* target = board[newY][newX];
            if (isEmpty(target)) {
                moves.emplace_back(newX, newY);
            } else if (isOpponent(target)) {
                moves.emplace_back(newX, newY);
                break;
            } else {
                break;
            }
        }
    }
    return moves;
}

// Queen Movement (Rook + Bishop)
std::vector<sf::Vector2i> Piece::getQueenMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const {
    std::vector<sf::Vector2i> moves = getRookMoves(board, position);
    std::vector<sf::Vector2i> bishopMoves = getBishopMoves(board, position);
    moves.insert(moves.end(), bishopMoves.begin(), bishopMoves.end());
    return moves;
}

// King Movement
std::vector<sf::Vector2i> Piece::getKingMoves(const std::vector<std::vector<Piece*>>& board, sf::Vector2i position) const {
    std::vector<sf::Vector2i> moves;
    std::vector<sf::Vector2i> directions = {
        {1,0}, {-1,0}, {0,1}, {0,-1},
        {1,1}, {1,-1}, {-1,1}, {-1,-1}
    };
    
    for (auto& dir : directions) {
        int newX = position.x + dir.x;
        int newY = position.y + dir.y;
        
        if (newX >= 0 && newX < 8 && newY >= 0 && newY < 8) {
            Piece* target = board[newY][newX];
            if (isEmpty(target) || isOpponent(target)) {
                moves.emplace_back(newX, newY);
            }
        }
    }
    return moves;
}