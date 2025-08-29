#include <gtest/gtest.h>
#include "../include/Piece.hpp"
#include "../include/Board.hpp"
#include "../include/Game.hpp"
#include "../include/Player.hpp"
#include <SFML/Graphics.hpp>
#include <algorithm>

class ChessTest : public ::testing::Test {
protected:
    void SetUp() override {
    sf::Image image;
    image.resize({1, 1}, sf::Color::White);
    ASSERT_TRUE(texture.loadFromImage(image));  
    }
    
    sf::Texture texture;
    
    std::vector<std::vector<Piece*>> createEmptyBoardPtrs() {
        std::vector<std::vector<Piece*>> board(8, std::vector<Piece*>(8, nullptr));
        return board;
    }
    
    bool containsMove(const std::vector<sf::Vector2i>& moves, sf::Vector2i target) {
        return std::find(moves.begin(), moves.end(), target) != moves.end();
    }
};


TEST_F(ChessTest, BishopMovesEmptyBoard) {
    Piece bishop(PieceType::BISHOP, PieceColor::WHITE, texture);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &bishop;
    
    std::vector<sf::Vector2i> moves = bishop.getValidMoves(board, {3, 3});
    
    EXPECT_EQ(moves.size(), 13);
    EXPECT_TRUE(containsMove(moves, {0, 0}));
    EXPECT_TRUE(containsMove(moves, {7, 7}));
    EXPECT_TRUE(containsMove(moves, {0, 6}));
    EXPECT_TRUE(containsMove(moves, {6, 0}));
    EXPECT_FALSE(containsMove(moves, {3, 4}));
}

TEST_F(ChessTest, BishopMovesBlocked) {
    Piece bishop(PieceType::BISHOP, PieceColor::WHITE, texture);
    Piece blocker(PieceType::PAWN, PieceColor::WHITE, texture);
    
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &bishop;
    board[5][5] = &blocker;
    
    std::vector<sf::Vector2i> moves = bishop.getValidMoves(board, {3, 3});
    
    EXPECT_TRUE(containsMove(moves, {4, 4}));
    EXPECT_FALSE(containsMove(moves, {5, 5}));
    EXPECT_FALSE(containsMove(moves, {6, 6}));
}

TEST_F(ChessTest, BishopCapture) {
    Piece bishop(PieceType::BISHOP, PieceColor::WHITE, texture);
    Piece enemy(PieceType::PAWN, PieceColor::BLACK, texture);
    
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &bishop;
    board[5][5] = &enemy;
    
    std::vector<sf::Vector2i> moves = bishop.getValidMoves(board, {3, 3});
    
    EXPECT_TRUE(containsMove(moves, {5, 5}));
    EXPECT_FALSE(containsMove(moves, {6, 6}));
}

TEST_F(ChessTest, RookMovesEmptyBoard) {
    Piece rook(PieceType::ROOK, PieceColor::WHITE, texture);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &rook;
    
    std::vector<sf::Vector2i> moves = rook.getValidMoves(board, {3, 3});
    
    EXPECT_EQ(moves.size(), 14);
    
    for (int x = 0; x < 8; x++) {
        if (x != 3) {
            EXPECT_TRUE(containsMove(moves, {x, 3}));
        }
    }
    
    for (int y = 0; y < 8; y++) {
        if (y != 3) {
            EXPECT_TRUE(containsMove(moves, {3, y}));
        }
    }
    
    EXPECT_FALSE(containsMove(moves, {4, 4}));
}

TEST_F(ChessTest, KnightMovesCenter) {
    Piece knight(PieceType::KNIGHT, PieceColor::WHITE, texture);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &knight;
    
    std::vector<sf::Vector2i> moves = knight.getValidMoves(board, {3, 3});
    
    EXPECT_EQ(moves.size(), 8);
    
    std::vector<sf::Vector2i> expectedMoves = {
        {5, 4}, {5, 2}, {1, 4}, {1, 2},
        {4, 5}, {4, 1}, {2, 5}, {2, 1}
    };
    
    for (const auto& expected : expectedMoves) {
        EXPECT_TRUE(containsMove(moves, expected));
    }
}

TEST_F(ChessTest, KnightMovesCorner) {
    Piece knight(PieceType::KNIGHT, PieceColor::WHITE, texture);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[0][0] = &knight;
    
    std::vector<sf::Vector2i> moves = knight.getValidMoves(board, {0, 0});
    
    EXPECT_EQ(moves.size(), 2);
    EXPECT_TRUE(containsMove(moves, {2, 1}));
    EXPECT_TRUE(containsMove(moves, {1, 2}));
}

TEST_F(ChessTest, PawnInitialMoves) {
    Piece pawn(PieceType::PAWN, PieceColor::WHITE, texture);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[6][3] = &pawn;
    
    std::vector<sf::Vector2i> moves = pawn.getValidMoves(board, {3, 6});
    
    EXPECT_TRUE(containsMove(moves, {3, 5}));
    EXPECT_TRUE(containsMove(moves, {3, 4}));
}

TEST_F(ChessTest, PawnMovedOnce) {
    Piece pawn(PieceType::PAWN, PieceColor::WHITE, texture);
    pawn.setHasMoved(true);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[4][3] = &pawn;
    
    std::vector<sf::Vector2i> moves = pawn.getValidMoves(board, {3, 4});
    
    EXPECT_EQ(moves.size(), 1);
    EXPECT_TRUE(containsMove(moves, {3, 3}));
    EXPECT_FALSE(containsMove(moves, {3, 2}));
}

TEST_F(ChessTest, PawnCapture) {
    Piece whitePawn(PieceType::PAWN, PieceColor::WHITE, texture);
    Piece blackPawn1(PieceType::PAWN, PieceColor::BLACK, texture);
    Piece blackPawn2(PieceType::PAWN, PieceColor::BLACK, texture);
    
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[4][3] = &whitePawn;
    board[3][2] = &blackPawn1;
    board[3][4] = &blackPawn2;
    
    std::vector<sf::Vector2i> moves = whitePawn.getValidMoves(board, {3, 4});
    
    EXPECT_TRUE(containsMove(moves, {2, 3}));
    EXPECT_TRUE(containsMove(moves, {4, 3}));
    EXPECT_TRUE(containsMove(moves, {3, 3}));
}

TEST_F(ChessTest, PawnBlocked) {
    Piece whitePawn(PieceType::PAWN, PieceColor::WHITE, texture);
    Piece blocker(PieceType::PAWN, PieceColor::BLACK, texture);
    
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[4][3] = &whitePawn;
    board[3][3] = &blocker;
    
    std::vector<sf::Vector2i> moves = whitePawn.getValidMoves(board, {3, 4});
    
    EXPECT_EQ(moves.size(), 0);
}

TEST_F(ChessTest, BlackPawnDirection) {
    Piece blackPawn(PieceType::PAWN, PieceColor::BLACK, texture);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[1][3] = &blackPawn;
    
    std::vector<sf::Vector2i> moves = blackPawn.getValidMoves(board, {3, 1});
    
    EXPECT_TRUE(containsMove(moves, {3, 2}));
    EXPECT_TRUE(containsMove(moves, {3, 3}));
}

TEST_F(ChessTest, KingMoves) {
    Piece king(PieceType::KING, PieceColor::WHITE, texture);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &king;
    
    std::vector<sf::Vector2i> moves = king.getValidMoves(board, {3, 3});
    
    EXPECT_EQ(moves.size(), 8);
    
    std::vector<sf::Vector2i> expectedMoves = {
        {2, 2}, {2, 3}, {2, 4},
        {3, 2}, {3, 4},
        {4, 2}, {4, 3}, {4, 4}
    };
    
    for (const auto& expected : expectedMoves) {
        EXPECT_TRUE(containsMove(moves, expected));
    }
}

TEST_F(ChessTest, KingEdgeConstraints) {
    Piece king(PieceType::KING, PieceColor::WHITE, texture);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[0][0] = &king;
    
    std::vector<sf::Vector2i> moves = king.getValidMoves(board, {0, 0});
    
    EXPECT_EQ(moves.size(), 3);
    EXPECT_TRUE(containsMove(moves, {0, 1}));
    EXPECT_TRUE(containsMove(moves, {1, 0}));
    EXPECT_TRUE(containsMove(moves, {1, 1}));
}

TEST_F(ChessTest, QueenMoves) {
    Piece queen(PieceType::QUEEN, PieceColor::WHITE, texture);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &queen;
    
    std::vector<sf::Vector2i> moves = queen.getValidMoves(board, {3, 3});
    
    EXPECT_EQ(moves.size(), 27);
    
    EXPECT_TRUE(containsMove(moves, {0, 3}));
    EXPECT_TRUE(containsMove(moves, {3, 0}));
    EXPECT_TRUE(containsMove(moves, {0, 0}));
    EXPECT_TRUE(containsMove(moves, {7, 7}));
}

TEST_F(ChessTest, GameInitialization) {
    Game game("Player1", "Player2");
    
    EXPECT_EQ(game.getCurrentPlayer().getName(), "Player1");
    EXPECT_EQ(game.getCurrentPlayer().getColor(), PieceColor::WHITE);
    EXPECT_EQ(game.getOpponentPlayer().getName(), "Player2");
    EXPECT_EQ(game.getOpponentPlayer().getColor(), PieceColor::BLACK);
}

TEST_F(ChessTest, GameTurnSwitching) {
    Game game("Alice", "Bob");
    
    EXPECT_EQ(game.getCurrentPlayer().getName(), "Alice");
    
    EXPECT_TRUE(game.makeMove({4, 6}, {4, 4}));
    
    EXPECT_EQ(game.getCurrentPlayer().getName(), "Bob");
    EXPECT_EQ(game.getCurrentPlayer().getColor(), PieceColor::BLACK);
}

TEST_F(ChessTest, GameInvalidPlayerMove) {
    Game game("Alice", "Bob");
    
    EXPECT_FALSE(game.makeMove({4, 1}, {4, 3}));
    
    EXPECT_EQ(game.getCurrentPlayer().getName(), "Alice");
}

TEST_F(ChessTest, GameMoveHistory) {
    Game game("Alice", "Bob");
    
    game.makeMove({4, 6}, {4, 4});
    game.makeMove({4, 1}, {4, 3});
    
    auto history = game.getMoveHistory();
    EXPECT_EQ(history.size(), 2);
    EXPECT_EQ(history[0].first, sf::Vector2i(4, 6));
    EXPECT_EQ(history[0].second, sf::Vector2i(4, 4));
    EXPECT_EQ(history[1].first, sf::Vector2i(4, 1));
    EXPECT_EQ(history[1].second, sf::Vector2i(4, 3));
}

TEST_F(ChessTest, GameIsCurrentPlayersPiece) {
    Game game("Alice", "Bob");
    
    Piece* whitePawn = game.getBoard().getPieceAt({4, 6});
    Piece* blackPawn = game.getBoard().getPieceAt({4, 1});
    
    EXPECT_TRUE(game.isCurrentPlayersPiece(whitePawn));
    EXPECT_FALSE(game.isCurrentPlayersPiece(blackPawn));
    
    game.makeMove({4, 6}, {4, 4});
    
    EXPECT_FALSE(game.isCurrentPlayersPiece(whitePawn));
    EXPECT_TRUE(game.isCurrentPlayersPiece(blackPawn));
}
// Board test
TEST_F(ChessTest, BoardInitialization) {
    Board board;
    
    Piece* whiteKing = board.getPieceAt({4, 7});
    ASSERT_NE(whiteKing, nullptr);
    EXPECT_EQ(whiteKing->getType(), PieceType::KING);
    EXPECT_EQ(whiteKing->getColor(), PieceColor::WHITE);
    
    Piece* blackKing = board.getPieceAt({4, 0});
    ASSERT_NE(blackKing, nullptr);
    EXPECT_EQ(blackKing->getType(), PieceType::KING);
    EXPECT_EQ(blackKing->getColor(), PieceColor::BLACK);
    
    for (int x = 0; x < 8; x++) {
        Piece* whitePawn = board.getPieceAt({x, 6});
        ASSERT_NE(whitePawn, nullptr);
        EXPECT_EQ(whitePawn->getType(), PieceType::PAWN);
        EXPECT_EQ(whitePawn->getColor(), PieceColor::WHITE);
        
        Piece* blackPawn = board.getPieceAt({x, 1});
        ASSERT_NE(blackPawn, nullptr);
        EXPECT_EQ(blackPawn->getType(), PieceType::PAWN);
        EXPECT_EQ(blackPawn->getColor(), PieceColor::BLACK);
    }
    
    for (int y = 2; y < 6; y++) {
        for (int x = 0; x < 8; x++) {
            EXPECT_EQ(board.getPieceAt({x, y}), nullptr);
        }
    }
}

TEST_F(ChessTest, BoardValidMove) {
    Board board;
    
    EXPECT_TRUE(board.movePiece({4, 6}, {4, 4}));
    
    Piece* pawn = board.getPieceAt({4, 4});
    ASSERT_NE(pawn, nullptr);
    EXPECT_EQ(pawn->getType(), PieceType::PAWN);
    EXPECT_EQ(pawn->getColor(), PieceColor::WHITE);
    
    EXPECT_EQ(board.getPieceAt({4, 6}), nullptr);
}

TEST_F(ChessTest, BoardInvalidMove) {
    Board board;
    
    EXPECT_FALSE(board.movePiece({4, 6}, {4, 3}));
    
    EXPECT_NE(board.getPieceAt({4, 6}), nullptr);
    EXPECT_EQ(board.getPieceAt({4, 3}), nullptr);
}

TEST_F(ChessTest, BoardOutOfBounds) {
    Board board;
    
    EXPECT_EQ(board.getPieceAt({-1, 0}), nullptr);
    EXPECT_EQ(board.getPieceAt({8, 0}), nullptr);
    EXPECT_EQ(board.getPieceAt({0, -1}), nullptr);
    EXPECT_EQ(board.getPieceAt({0, 8}), nullptr);
}

TEST_F(ChessTest, BoardCapture) {
    Board board;
    
    board.movePiece({4, 6}, {4, 4});
    board.movePiece({3, 1}, {3, 3});
    board.movePiece({4, 4}, {3, 3});
    
    Piece* piece = board.getPieceAt({3, 3});
    ASSERT_NE(piece, nullptr);
    EXPECT_EQ(piece->getColor(), PieceColor::WHITE);
}

// Player Tests
TEST_F(ChessTest, PlayerCreation) {
    Player player("TestPlayer", PieceColor::WHITE);
    
    EXPECT_EQ(player.getName(), "TestPlayer");
    EXPECT_EQ(player.getColor(), PieceColor::WHITE);
    EXPECT_TRUE(player.getCapturedPieces().empty());
}

TEST_F(ChessTest, PlayerCapturedPieces) {
    Player player("TestPlayer", PieceColor::WHITE);
    
    player.addCapturedPiece(PieceType::PAWN);
    player.addCapturedPiece(PieceType::KNIGHT);
    
    const auto& captured = player.getCapturedPieces();
    EXPECT_EQ(captured.size(), 2);
    EXPECT_EQ(captured[0], PieceType::PAWN);
    EXPECT_EQ(captured[1], PieceType::KNIGHT);
}
TEST_F(ChessTest, PieceIsOpponent) {
    Piece whitePiece(PieceType::PAWN, PieceColor::WHITE, texture);
    Piece blackPiece(PieceType::PAWN, PieceColor::BLACK, texture);
    
    EXPECT_TRUE(whitePiece.isOpponent(&blackPiece));
    EXPECT_TRUE(blackPiece.isOpponent(&whitePiece));
    EXPECT_FALSE(whitePiece.isOpponent(&whitePiece));
    EXPECT_FALSE(blackPiece.isOpponent(&blackPiece));
    EXPECT_FALSE(whitePiece.isOpponent(nullptr));
}

TEST_F(ChessTest, PieceIsEmpty) {
    Piece piece(PieceType::PAWN, PieceColor::WHITE, texture);
    Piece emptyPiece(PieceType::NONE, PieceColor::WHITE, texture);
    
    EXPECT_FALSE(piece.isEmpty(&piece));
    EXPECT_TRUE(piece.isEmpty(&emptyPiece));
    EXPECT_TRUE(piece.isEmpty(nullptr));
}

TEST_F(ChessTest, PieceHasMoved) {
    Piece piece(PieceType::PAWN, PieceColor::WHITE, texture);
    
    EXPECT_FALSE(piece.getHasMoved());
    
    piece.setHasMoved(true);
    EXPECT_TRUE(piece.getHasMoved());
    
    piece.setHasMoved(false);
    EXPECT_FALSE(piece.getHasMoved());
}

TEST_F(ChessTest, EdgeCaseBoundaryMoves) {
    Piece rook(PieceType::ROOK, PieceColor::WHITE, texture);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[0][0] = &rook;
    
    std::vector<sf::Vector2i> moves = rook.getValidMoves(board, {0, 0});
    
    EXPECT_EQ(moves.size(), 14);
    EXPECT_TRUE(containsMove(moves, {7, 0}));
    EXPECT_TRUE(containsMove(moves, {0, 7}));
    EXPECT_FALSE(containsMove(moves, {-1, 0}));
    EXPECT_FALSE(containsMove(moves, {0, -1}));
}

