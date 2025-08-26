#pragma once
#include "Board.hpp"
#include "Player.hpp"

class Game {
public:
    Game(const std::string& whiteName, const std::string& blackName);

    Player& getCurrentPlayer();
    Player& getOpponentPlayer();
    void nextTurn();
    bool isCurrentPlayersPiece(Piece* piece) const;
    Board& getBoard();

    // Methods to check game state
    bool isCheck() const;
    bool isCheckmate() const;
    bool isStalemate() const;
    bool makeMove(sf::Vector2i from, sf::Vector2i to);
    void handlePawnPromotion(sf::Vector2i position);
    bool isCastlingValid(sf::Vector2i from, sf::Vector2i to) const;
    std::vector<std::pair<sf::Vector2i, sf::Vector2i>> getMoveHistory() const;

private:
    Board board;
    Player whitePlayer;
    Player blackPlayer;
    bool whiteTurn;
    std::vector<std::pair<sf::Vector2i, sf::Vector2i>> moveHistory;
};