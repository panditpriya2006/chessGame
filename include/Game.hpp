#pragma once
#include "Board.hpp"
#include "Player.hpp"

class Game {
public:
    Game(const std::string& whiteName, const std::string& blackName);

    Player& getCurrentPlayer();
    Player& getOpponentPlayer();
    const Player& getCurrentPlayer() const;
    const Player& getOpponentPlayer() const;
    void nextTurn();
    bool isCurrentPlayersPiece(Piece* piece) const;
    Board& getBoard();
    const Board& getBoard() const;

    // Methods to check game state
    bool isCheck() const;
    bool isCheckmate() const;
    bool isStalemate() const;
    bool isGameOver() const;
    bool makeMove(sf::Vector2i from, sf::Vector2i to);
    void handlePawnPromotion(sf::Vector2i position);
    bool isCastlingValid(sf::Vector2i from, sf::Vector2i to) const;
    bool isMoveLegal(int fromX, int fromY, int toX, int toY) const;
    std::vector<std::pair<sf::Vector2i, sf::Vector2i>> getMoveHistory() const;

private:
    Board board;
    Player whitePlayer;
    Player blackPlayer;
    bool whiteTurn;
    std::vector<std::pair<sf::Vector2i, sf::Vector2i>> moveHistory;

    bool squareAttacked(const Board& b, sf::Vector2i square, PieceColor byColor) const;
};