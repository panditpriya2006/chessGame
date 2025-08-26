#include "../include/Game.hpp"

Game::Game(const std::string& whiteName, const std::string& blackName)
    : whitePlayer(whiteName, PieceColor::WHITE)
    , blackPlayer(blackName, PieceColor::BLACK)
    , whiteTurn(true) {
    board.initializePieces();
}

Player& Game::getCurrentPlayer() {
    return whiteTurn ? whitePlayer : blackPlayer;
}

Player& Game::getOpponentPlayer() {
    return whiteTurn ? blackPlayer : whitePlayer;
}

void Game::nextTurn() {
    whiteTurn = !whiteTurn;
}

bool Game::isCurrentPlayersPiece(Piece* piece) const {
    if (!piece) return false;
    return (whiteTurn && piece->getColor() == PieceColor::WHITE) ||
           (!whiteTurn && piece->getColor() == PieceColor::BLACK);
}

Board& Game::getBoard() {
    return board;
}

bool Game::makeMove(sf::Vector2i from, sf::Vector2i to) {
    Piece* piece = board.getPieceAt(from);
    Piece* capturedPiece = board.getPieceAt(to);
    
    if (!isCurrentPlayersPiece(piece)) {
        return false;
    }
    
    if (capturedPiece && capturedPiece->getType() != PieceType::NONE) {
        getCurrentPlayer().addCapturedPiece(capturedPiece->getType());
    }
    
    if (board.movePiece(from, to)) {
        moveHistory.push_back({from, to});
        
        if (piece->getType() == PieceType::PAWN) {
            int targetRow = to.y;
            if ((piece->getColor() == PieceColor::WHITE && targetRow == 0) ||
                (piece->getColor() == PieceColor::BLACK && targetRow == 7)) {
                handlePawnPromotion(to);
            }
        }
        
        nextTurn();
        return true;
    }
    return false;
}

void Game::handlePawnPromotion(sf::Vector2i position) {
    // Default promote to Queen for now
    // TODO: Add UI for piece selection
    board.promotePawn(position, PieceType::QUEEN);
}

bool Game::isCastlingValid(sf::Vector2i from, sf::Vector2i to) const {
    // TODO: Implement castling validation 
    return false;
}

bool Game::isCheck() const {
    // TODO: Implement check detection
    return false;
}

bool Game::isCheckmate() const {
    // TODO: Implement checkmate detection
    return false;
}

bool Game::isStalemate() const {
    // TODO: Implement stalemate detection
    return false;
}

std::vector<std::pair<sf::Vector2i, sf::Vector2i>> Game::getMoveHistory() const {
    return moveHistory;
}