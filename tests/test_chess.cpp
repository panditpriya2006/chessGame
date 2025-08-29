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

TEST(ChessTest, InitialPlacement) {
    Board board;

    // pawn check
    EXPECT_EQ(board.getPieceAt(sf::Vector2i(7, 6))->getType(), PieceType::PAWN); //  white pawn
    EXPECT_EQ(board.getPieceAt(sf::Vector2i(0, 1))->getType(), PieceType::PAWN); // black pawn

   // rook knight queen
    EXPECT_EQ(board.getPieceAt(sf::Vector2i(0, 0))->getType(), PieceType::ROOK);  // black rook
    EXPECT_EQ(board.getPieceAt(sf::Vector2i(4, 0))->getType(), PieceType::KING);  // black king 
    EXPECT_EQ(board.getPieceAt(sf::Vector2i(3, 7))->getType(), PieceType::QUEEN); // white queen 

    // random middle
    EXPECT_EQ(board.getPieceAt(sf::Vector2i(4, 4)), nullptr); // e4 should be empty at start
}

TEST(ChessTest, InvalidCastling) {
    Board board;

    // no path
    EXPECT_FALSE(board.performCastling(sf::Vector2i(4, 7), sf::Vector2i(6, 7)));

    // should fail
    EXPECT_EQ(board.getPieceAt(sf::Vector2i(4, 7))->getType(), PieceType::KING);
}

TEST(ChessTest, InvalidPawnMove) {
    Board board;
    //  sideways pawn move
    EXPECT_FALSE(board.movePiece(sf::Vector2i(0, 6), sf::Vector2i(1, 6)));

    // pawn should not move
    EXPECT_NE(board.getPieceAt(sf::Vector2i(0, 6)), nullptr);
    EXPECT_EQ(board.getPieceAt(sf::Vector2i(1, 6)), nullptr);
}

TEST(ChessTest, PromotePawnToQueen) {
    Board board;

    // move a white pawn to last
    board.movePiece(sf::Vector2i(0, 6), sf::Vector2i(0, 1)); 
    board.movePiece(sf::Vector2i(0, 1), sf::Vector2i(0, 0)); 

    // promote it
    board.promotePawn(sf::Vector2i(0, 0), PieceType::QUEEN);
    Piece* piece = board.getPieceAt(sf::Vector2i(0, 0));
    ASSERT_NE(piece, nullptr);
    EXPECT_EQ(piece->getType(), PieceType::QUEEN);
    EXPECT_EQ(piece->getColor(), PieceColor::WHITE);
}


//Game Rule tests

TEST(ChessTest, WhiteFirst) {
    Game game("White", "Black");
    EXPECT_EQ(game.getCurrentPlayer().getColor(), PieceColor::WHITE);
}

TEST(ChessTest, AlternatingTurns) {
    Game game("White", "Black");

    //  white move
    game.makeMove(sf::Vector2i(4, 1), sf::Vector2i(4, 3)); 
    EXPECT_EQ(game.getCurrentPlayer().getColor(), PieceColor::BLACK);

    // black move
    game.makeMove(sf::Vector2i(4, 6), sf::Vector2i(4, 4)); 
    EXPECT_EQ(game.getCurrentPlayer().getColor(), PieceColor::WHITE);
}

TEST_F(ChessTest, GamePawnCapture) {
    Game game2;

    // if white moves forward
    game2.makeMove({0, 6}, {0, 4});
    // black pawn moves
    game2.makeMove({1, 1}, {1, 3});
    // white pawn gets black pawn
    EXPECT_TRUE(game2.makeMove({0, 4}, {1, 3}));

    Piece* piece = game2.getBoard().getPieceAt({1, 3});
    ASSERT_NE(piece, nullptr);
    EXPECT_EQ(piece->getColor(), Piece::WHITE); // see if pawn capture works
}

TEST_F(ChessTest, KnightCapture) {
    Game game3;

    // move white knight
    game3.makeMove({1, 7}, {2, 5});  
    game3.makeMove({0, 1}, {0, 2});  

    // move pawn
    game3.makeMove({2, 6}, {2, 4});  
    game3.makeMove({3, 1}, {3, 3});  // c3

    //  knight captures
    EXPECT_TRUE(game3.makeMove({2, 5}, {3, 3}));

    Piece* piece = game3.getBoard().getPieceAt({3, 3});
    ASSERT_NE(piece, nullptr);
    EXPECT_EQ(piece->getType(), Piece::KNIGHT);
    EXPECT_EQ(piece->getColor(), Piece::WHITE);  // see if white knight properly there
}

TEST_F(ChessTest, QueenCapture) {
    Game game4;

    //  make space
    game4.makeMove({3, 6}, {3, 4}); // pawn at d2 -> d4
    game4.makeMove({0, 1}, {0, 2}); 

    //  move white queen
    game4.makeMove({3, 7}, {7, 3}); // queen captures black pawn (h5)

    Piece* piece = game4.getBoard().getPieceAt({7, 3});
    ASSERT_NE(piece, nullptr);
    EXPECT_EQ(piece->getType(), Piece::QUEEN);
    EXPECT_EQ(piece->getColor(), Piece::WHITE);  // see if piece is correct
}