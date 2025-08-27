#include "../include/Board.hpp"
#include <iostream>

Board::Board() {
    if (piecesTexture.loadFromFile("images/figures.png")) {
        initializePieces();
    } else {
        std::cerr << "Error loading pieces texture!" << std::endl;
    }
}

Board::Board(const Board& other) {
    piecesTexture = other.piecesTexture;
    pieces.resize(SIZE);
    for (auto& row : pieces) row.resize(SIZE);
    for (int y = 0; y < SIZE; ++y) {
        for (int x = 0; x < SIZE; ++x) {
            if (other.pieces[y][x]) {
                pieces[y][x] = std::make_unique<Piece>(other.pieces[y][x]->getType(), other.pieces[y][x]->getColor(), piecesTexture);
                pieces[y][x]->setHasMoved(other.pieces[y][x]->getHasMoved());
                pieces[y][x]->setPosition(sf::Vector2f(x * 56, y * 56));
                Piece* p = pieces[y][x].get();
                int typeIndex = getPieceTextureIndex(p->getType());
                int colorIndex = (p->getColor() == PieceColor::WHITE) ? 1 : 0;
                p->getSprite().setTextureRect(sf::IntRect(sf::Vector2i(typeIndex * 56, colorIndex * 56), sf::Vector2i(56, 56)));
            }
        }
    }
}

void Board::initializePieces() {
    pieces.resize(SIZE);
    for (auto& row : pieces) {
        row.resize(SIZE);
    }
    for (int x = 0; x < SIZE; x++) {
        pieces[1][x] = std::make_unique<Piece>(PieceType::PAWN, PieceColor::BLACK, piecesTexture);
        pieces[6][x] = std::make_unique<Piece>(PieceType::PAWN, PieceColor::WHITE, piecesTexture);
    }
    PieceType backRow[] = {
        PieceType::ROOK, PieceType::KNIGHT, PieceType::BISHOP, PieceType::QUEEN, 
        PieceType::KING, PieceType::BISHOP, PieceType::KNIGHT, PieceType::ROOK
    };
    for (int x = 0; x < SIZE; x++) {
        pieces[0][x] = std::make_unique<Piece>(backRow[x], PieceColor::BLACK, piecesTexture);
        pieces[7][x] = std::make_unique<Piece>(backRow[x], PieceColor::WHITE, piecesTexture);
    }
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            if (pieces[y][x]) {
                pieces[y][x]->setPosition(sf::Vector2f(x * 56, y * 56));
                Piece* piece = pieces[y][x].get();
                int typeIndex = getPieceTextureIndex(piece->getType()); // Use helper function
                int colorIndex = (piece->getColor() == PieceColor::WHITE) ? 1 : 0;
                piece->getSprite().setTextureRect(sf::IntRect(
                    sf::Vector2i(typeIndex * 56, colorIndex * 56),
                    sf::Vector2i(56, 56)
                ));
            }
        }
    }
}

int Board::getPieceTextureIndex(PieceType type) const {
    switch (type) {
        case PieceType::ROOK:   return 0;
        case PieceType::KNIGHT: return 1;
        case PieceType::BISHOP: return 2;
        case PieceType::QUEEN:  return 3;
        case PieceType::KING:   return 4;
        case PieceType::PAWN:   return 5;
        default: return 0;
    }
}
void Board::draw(sf::RenderWindow& window) {
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            if (pieces[y][x]) {
                window.draw(pieces[y][x]->getSprite());
            }
        }
    }
}

Piece* Board::getPieceAt(sf::Vector2i position) const {
    if (position.x < 0 || position.x >= SIZE || position.y < 0 || position.y >= SIZE) {
        return nullptr;
    }
    return pieces[position.y][position.x].get();
}

std::vector<sf::Vector2i> Board::getValidMoves(sf::Vector2i position) const {
    Piece* piece = getPieceAt(position);
    if (!piece || piece->getType() == PieceType::NONE) {
        return {};
    }
    
   
    std::vector<std::vector<Piece*>> boardPtrs(SIZE, std::vector<Piece*>(SIZE));
    for (int y = 0; y < SIZE; y++) {
        for (int x = 0; x < SIZE; x++) {
            boardPtrs[y][x] = pieces[y][x].get();
        }
    }
    
    return piece->getValidMoves(boardPtrs, position);
}

bool Board::movePiece(sf::Vector2i from, sf::Vector2i to) {
    Piece* piece = getPieceAt(from);
    if (!piece) return false;
    
    auto validMoves = getValidMoves(from);
    bool isValid = false;
    for (const auto& move : validMoves) {
        if (move.x == to.x && move.y == to.y) {
            isValid = true;
            break;
        }
    }
    
    if (!isValid) return false;
    
    pieces[to.y][to.x] = std::move(pieces[from.y][from.x]);
    pieces[to.y][to.x]->setHasMoved(true);
    pieces[to.y][to.x]->setPosition(sf::Vector2f(to.x * 56, to.y * 56));
    
    pieces[from.y][from.x] = nullptr;
    
    return true;
}

bool Board::isValidPosition(sf::Vector2i position) const {
    return position.x >= 0 && position.x < SIZE && 
           position.y >= 0 && position.y < SIZE;
}

void Board::promotePawn(sf::Vector2i position, PieceType newType) {
    if (!isValidPosition(position)) return;
    
    Piece* pawn = getPieceAt(position);
    if (!pawn || pawn->getType() != PieceType::PAWN) return;
    
    PieceColor color = pawn->getColor();
    pieces[position.y][position.x] = std::make_unique<Piece>(newType, color, piecesTexture);
    pieces[position.y][position.x]->setPosition(sf::Vector2f(position.x * 56, position.y * 56));

    Piece* piece = pieces[position.y][position.x].get();
    int typeIndex = getPieceTextureIndex(piece->getType()); // Use helper function
    int colorIndex = (piece->getColor() == PieceColor::WHITE) ? 1 : 0;
    piece->getSprite().setTextureRect(sf::IntRect(
        sf::Vector2i(typeIndex * 56, colorIndex * 56),
        sf::Vector2i(56, 56)
    ));
}

bool Board::performCastling(sf::Vector2i kingFrom, sf::Vector2i kingTo) {
    bool isKingside = (kingTo.x > kingFrom.x);
    int rookFromX = isKingside ? 7 : 0;
    int rookToX = isKingside ? kingTo.x - 1 : kingTo.x + 1;
    int y = kingFrom.y;

    Piece* king = getPieceAt(kingFrom);
    Piece* rook = getPieceAt({rookFromX, y});
    if (!king || !rook) return false;

    pieces[kingTo.y][kingTo.x] = std::move(pieces[kingFrom.y][kingFrom.x]);
    pieces[kingTo.y][kingTo.x]->setHasMoved(true);
    pieces[kingTo.y][kingTo.x]->setPosition(sf::Vector2f(kingTo.x * 56, kingTo.y * 56));
    pieces[kingFrom.y][kingFrom.x] = nullptr;

    pieces[y][rookToX] = std::move(pieces[y][rookFromX]);
    pieces[y][rookToX]->setHasMoved(true);
    pieces[y][rookToX]->setPosition(sf::Vector2f(rookToX * 56, y * 56));
    pieces[y][rookFromX] = nullptr;

    return true;
}