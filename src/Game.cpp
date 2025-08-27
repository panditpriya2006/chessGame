#include "../include/Game.hpp"
#include <iostream>
#include <algorithm>
#include <cstdlib>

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

const Player& Game::getCurrentPlayer() const {
    return whiteTurn ? whitePlayer : blackPlayer;
}

const Player& Game::getOpponentPlayer() const {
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

const Board& Game::getBoard() const {
    return board;
}

bool Game::makeMove(sf::Vector2i from, sf::Vector2i to) {
    Piece* piece = board.getPieceAt(from);
    Piece* targetBeforeMove = board.getPieceAt(to);
    
    if (!isCurrentPlayersPiece(piece)) {
        return false;
    }
    
    if (piece->getType() == PieceType::KING && std::abs(to.x - from.x) == 2) {
        if (!isCastlingValid(from, to)) return false;
        std::string moverName = getCurrentPlayer().getName();
        if (board.performCastling(from, to)) {
            moveHistory.push_back({from, to});
            nextTurn();
            std::cout << moverName << " castled!" << std::endl;
            if (isCheckmate()) {
                std::cout << "Checkmate! " << getOpponentPlayer().getName() << " wins!" << std::endl;
            } else if (isStalemate()) {
                std::cout << "Stalemate! Game is a draw." << std::endl;
            } else if (isCheck()) {
                std::cout << getCurrentPlayer().getName() << " is in check!" << std::endl;
            }
            return true;
        }
        return false;
    }
    if (!isMoveLegal(from.x, from.y, to.x, to.y)) {
        return false;
    }

    if (board.movePiece(from, to)) {
        if (targetBeforeMove && targetBeforeMove->getType() != PieceType::NONE && targetBeforeMove->getColor() != piece->getColor()) {
            getCurrentPlayer().addCapturedPiece(targetBeforeMove->getType());
        }
        moveHistory.push_back({from, to});
        
        if (piece->getType() == PieceType::PAWN) {
            int targetRow = to.y;
            if ((piece->getColor() == PieceColor::WHITE && targetRow == 0) ||
                (piece->getColor() == PieceColor::BLACK && targetRow == 7)) {
                handlePawnPromotion(to);
            }
        }
        
        nextTurn();
        
        if (isCheckmate()) {
            std::cout << "Checkmate! " << getOpponentPlayer().getName() << " wins!" << std::endl;
        } else if (isStalemate()) {
            std::cout << "Stalemate! Game is a draw." << std::endl;
        } else if (isCheck()) {
            std::cout << getCurrentPlayer().getName() << " is in check!" << std::endl;
        }
        
        return true;
    }
    return false;
}

void Game::handlePawnPromotion(sf::Vector2i position) {
    // Default promote to Queen for now
    std::string moverName = getCurrentPlayer().getName();
    board.promotePawn(position, PieceType::QUEEN);
    std::cout << moverName << " promoted a pawn to Queen!" << std::endl;
}

bool Game::isCastlingValid(sf::Vector2i from, sf::Vector2i to) const {
    Piece* king = board.getPieceAt(from);
    
    if (!king || king->getType() != PieceType::KING) return false;
    if (king->getHasMoved()) return false;
    if (isCheck()) return false;
    if (std::abs(to.x - from.x) != 2 || to.y != from.y) return false;
    
    bool isKingside = (to.x > from.x);
    int rookX = isKingside ? 7 : 0;
    int rookY = from.y;
    
    Piece* rook = board.getPieceAt({rookX, rookY});
    if (!rook || rook->getType() != PieceType::ROOK || 
        rook->getHasMoved() || rook->getColor() != king->getColor()) {
        return false;
    }
    
    int startX = std::min(from.x, rookX) + 1;
    int endX = std::max(from.x, rookX) - 1;
    
    for (int x = startX; x <= endX; x++) {
        if (board.getPieceAt({x, from.y}) != nullptr) {
            return false;
        }
    }
    
    Board testBoard(board);
    sf::Vector2i step1(from.x + (isKingside ? 1 : -1), from.y);
    sf::Vector2i dest(to.x, to.y);

    testBoard.movePiece(from, step1);
    if (squareAttacked(testBoard, step1, whiteTurn ? PieceColor::BLACK : PieceColor::WHITE)) return false;

    Board testBoard2(board);
    testBoard2.movePiece(from, dest);
    if (squareAttacked(testBoard2, dest, whiteTurn ? PieceColor::BLACK : PieceColor::WHITE)) return false;
    return true;
}

bool Game::isCheck() const {
    sf::Vector2i kingPos(-1, -1);
    PieceColor currentColor = whiteTurn ? PieceColor::WHITE : PieceColor::BLACK;
    
    for (int y = 0; y < 8 && kingPos.x == -1; y++) {
        for (int x = 0; x < 8; x++) {
            Piece* piece = board.getPieceAt({x, y});
            if (piece && piece->getType() == PieceType::KING && 
                piece->getColor() == currentColor) {
                kingPos = {x, y};
                break;
            }
        }
    }
    
    if (kingPos.x == -1) return false;
    return squareAttacked(board, kingPos, currentColor == PieceColor::WHITE ? PieceColor::BLACK : PieceColor::WHITE);
}

bool Game::isCheckmate() const {
    if (!isCheck()) {
        return false;
    }
    PieceColor currentColor = whiteTurn ? PieceColor::WHITE : PieceColor::BLACK;
    
    for (int fromY = 0; fromY < 8; fromY++) {
        for (int fromX = 0; fromX < 8; fromX++) {
            Piece* piece = board.getPieceAt({fromX, fromY});
            
            if (!piece || piece->getColor() != currentColor) {
                continue;
            }
            auto validMoves = board.getValidMoves({fromX, fromY});
            for (const auto& mv : validMoves) {
                if (isMoveLegal(fromX, fromY, mv.x, mv.y)) return false;
            }
        }
    }
    return true;
}

bool Game::isStalemate() const {
    if (isCheck()) {
        return false;
    }
    PieceColor currentColor = whiteTurn ? PieceColor::WHITE : PieceColor::BLACK;
    
    for (int y = 0; y < 8; y++) {
        for (int x = 0; x < 8; x++) {
            Piece* piece = board.getPieceAt({x, y});
            
            if (!piece || piece->getColor() != currentColor) {
                continue;
            }
            auto validMoves = board.getValidMoves({x, y});
            for (const auto& mv : validMoves) {
                if (isMoveLegal(x, y, mv.x, mv.y)) return false;
            }
        }
    }
    return true;
}

bool Game::isGameOver() const {
    return isCheckmate() || isStalemate();
}

std::vector<std::pair<sf::Vector2i, sf::Vector2i>> Game::getMoveHistory() const {
    return moveHistory;
}

bool Game::squareAttacked(const Board& b, sf::Vector2i square, PieceColor byColor) const {
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            Piece* p = b.getPieceAt({x,y});
            if (!p || p->getColor() != byColor) continue;
            auto moves = b.getValidMoves({x,y});
            for (auto& m : moves) {
                if (m == square) return true;
            }
        }
    }
    return false;
}

bool Game::isMoveLegal(int fromX, int fromY, int toX, int toY) const {
    Board test(board);
    if (!test.movePiece({fromX,fromY},{toX,toY})) return false;

    PieceColor movingColor = whiteTurn ? PieceColor::WHITE : PieceColor::BLACK;
    sf::Vector2i kingPos(-1,-1);
    for (int y = 0; y < 8 && kingPos.x == -1; ++y) {
        for (int x = 0; x < 8; ++x) {
            Piece* p = test.getPieceAt({x,y});
            if (p && p->getType() == PieceType::KING && p->getColor() == movingColor) { 
                kingPos = {x,y}; 
                break; 
            }
        }
    }
    if (kingPos.x == -1) return false;
    return !squareAttacked(test, kingPos, movingColor == PieceColor::WHITE ? PieceColor::BLACK : PieceColor::WHITE);
}