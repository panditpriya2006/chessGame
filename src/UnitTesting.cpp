#include <gtest/gtest.h>
#include "../include/Piece.hpp"
#include "../include/Board.hpp"
#include "../include/Game.hpp"
#include "../include/Player.hpp"
#include <SFML/Graphics.hpp>
#include <algorithm>

// testing player //

TEST(PlayerTest, constructAndGet){
    Player p("Bob", PieceColor::WHITE);

    EXPECT_EQ(p.getName(), "Bob");
    EXPECT_EQ(p.getColor(), PieceColor::WHITE);
    EXPECT_TRUE(p.getCapturedPieces().empty());
}

TEST(PlayerTest, capturedPiece){
    Player p("Lily", PieceColor::BLACK);

    p.addCapturedPiece(PieceType::PAWN);
    p.addCapturedPiece(PieceType::QUEEN);

    std::vector<PieceType>& capturedP = p.getCapturedPieces();

    ASSERT_EQ(captured.size(), 2);
    EXPECT_EQ(captured[0], PieceType::PAWN);
    EXPECT_EQ(captured[1], PieceType::QUEEN);
}

TEST(PlayerTest, CapturedPiecesPersist) {
    Player p("Eve", PieceColor::WHITE);

    EXPECT_TRUE(p.getCapturedPieces().empty());

    p.addCapturedPiece(PieceType::ROOK);
    EXPECT_EQ(p.getCapturedPieces().size(), 1);

    p.addCapturedPiece(PieceType::BISHOP);
    EXPECT_EQ(p.getCapturedPieces().size(), 2);

    EXPECT_EQ(p.getCapturedPieces()[0], PieceType::ROOK);
    EXPECT_EQ(p.getCapturedPieces()[1], PieceType::BISHOP);
}


// testing pieces //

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

// special cases for pieces // 


TEST_F(ChessTest, RookBlockedByFriendly) {
    Piece rook(PieceType::ROOK, PieceColor::WHITE, texture);
    Piece blocker(PieceType::PAWN, PieceColor::WHITE, texture);

    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &rook;
    board[3][5] = &blocker;  // friendly pawn blocks

    std::vector<sf::Vector2i> moves = rook.getValidMoves(board, {3, 3});

    EXPECT_TRUE(containsMove(moves, {3, 4}));   // can move until just before blocker
    EXPECT_FALSE(containsMove(moves, {3, 5}));  // cannot move onto blocker
    EXPECT_FALSE(containsMove(moves, {3, 6}));  // cannot move past blocker
}

TEST_F(ChessTest, QueenCaptureStopsFurtherMoves) {
    Piece queen(PieceType::QUEEN, PieceColor::WHITE, texture);
    Piece enemy(PieceType::PAWN, PieceColor::BLACK, texture);

    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &queen;
    board[3][6] = &enemy; // enemy directly ahead in same column

    std::vector<sf::Vector2i> moves = queen.getValidMoves(board, {3, 3});

    EXPECT_TRUE(containsMove(moves, {3, 6}));  // can capture
    EXPECT_FALSE(containsMove(moves, {3, 7})); // cannot move past
}

TEST_F(ChessTest, BishopEdgeConstraints) {
    Piece bishop(PieceType::BISHOP, PieceColor::WHITE, texture);

    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[0][0] = &bishop;  // corner

    std::vector<sf::Vector2i> moves = bishop.getValidMoves(board, {0, 0});

    EXPECT_EQ(moves.size(), 7);
    EXPECT_TRUE(containsMove(moves, {1, 1}));
    EXPECT_TRUE(containsMove(moves, {7, 7}));
}

TEST_F(ChessTest, PawnPromotion) {
    Piece pawn(PieceType::PAWN, PieceColor::WHITE, texture);

    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[1][0] = &pawn; // one step from promotion

    std::vector<sf::Vector2i> moves = pawn.getValidMoves(board, {0, 1});

    EXPECT_TRUE(containsMove(moves, {0, 0}));  // final rank
}

TEST_F(ChessTest, EnPassantCapture) {
    Piece whitePawn(PieceType::PAWN, PieceColor::WHITE, texture);
    Piece blackPawn(PieceType::PAWN, PieceColor::BLACK, texture);

    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][4] = &whitePawn; // white pawn on 4th rank
    board[3][5] = &blackPawn; // black pawn just moved two squares and is adjacent

    // simulate black's double move last turn
    blackPawn.setHasMoved(true);

    std::vector<sf::Vector2i> moves = whitePawn.getValidMoves(board, {4, 3});

    EXPECT_TRUE(containsMove(moves, {5, 2})); //white pawn capture en passant target
}

TEST_F(ChessTest, KingCannotMoveIntoCheck) {
    Piece king(PieceType::KING, PieceColor::WHITE, texture);
    Piece enemyRook(PieceType::ROOK, PieceColor::BLACK, texture);

    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &king;
    board[3][5] = &enemyRook;

    std::vector<sf::Vector2i> moves = king.getValidMoves(board, {3, 3});

    // King should NOT be able to step into check
    EXPECT_FALSE(containsMove(moves, {3, 4})); // because this square is controlled by rook
}

// testing board //


// testing game //