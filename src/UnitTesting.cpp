#include "../include/Player.hpp"
#include "../include/Piece.hpp"
#include "../include/Board.hpp"
#include "../include/Game.hpp"
#include <vector>
#include <iostream>
#include <algorithm>
#include <cstdlib>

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
    EXPECT_EQ(captured[0], PiecesType::PAWN);
    EXPECT_EQ(captured[1], PiecesType::QUEEN);
}

// testing pieces //

std::vector<std::vector<Piece*>> createEmptyBoardPtrs() {
    return std::vector<std::vector<Piece*>>(8, std::vector<Piece*>(8, nullptr));
}

TEST(PieceTest, opponentAndEmpty) {
    sf::Texture empty;
    Piece wPawn(PieceType::PAWN, PieceColor::WHITE, empty);
    Piece bPawn(PieceType::PAWN, PieceColor::BLACK, empty);
    Piece empty(PieceType::NONE, PieceColor::WHITE, empty);

    EXPECT_TRUE(wPawn.isOpponent(&bPawn));
    EXPECT_FALSE(wPawn.isOpponent(&wPawn));
    EXPECT_FALSE(wPawn.isOpponent(nullptr));

    EXPECT_TRUE(wPawn.isEmpty(nullptr));
    EXPECT_TRUE(wPawn.isEmpty(&empty));
    EXPECT_FALSE(wPawn.isEmpty(&bPawn));
}

TEST(PieceTest, pawnMoves) {
    sf::Texture empty;
    Piece pawn(PieceType::PAWN, PieceColor::WHITE, empty);
    auto board = createEmptyBoardPtrs();
    board[6][3] = &pawn;

    std::vector<sf::Vector2i> moves = pawn.getPawnMoves(board, {3,6});
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{3,5}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{3,4}), moves.end());
}

TEST(PieceTest, rookMoves) {
    sf::Texture empty;
    Piece rook(PieceType::ROOK, PieceColor::WHITE, empty);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[0][0] = &rook;

    std::vector<sf::Vector2i> moves = rook.getRookMoves(board, {0,0});
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{0,7}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{7,0}), moves.end());
}

TEST(PieceTest, knightMoves) {
    sf::Texture empty;
    Piece knight(PieceType::KNIGHT, PieceColor::WHITE, empty);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[4][4] = &knight;

    std::vector<sf::Vector2i> moves = knight.getKnightMoves(board, {4,4});
    EXPECT_EQ(moves.size(), 8);
}

TEST(PieceTest, bishopMoves) { // 13 possiblle moves (diagonal)
    sf::Texture empty;
    Piece bishop(PieceType::BISHOP, PieceColor::WHITE, empty);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &bishop;
    EXPECT_EQ(moves.size(), 13);

    std::vector<sf::Vector2i> moves = bishop.getBishopMoves(board, {3,3});
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{0,0}), moves.end()); 
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{2,2}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{1,1}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{2,4}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{1,5}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{0,6}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{4,2}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{5,1}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{6,0}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{4,4}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{5,5}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{6,6}), moves.end());
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{7,7}), moves.end());
}

TEST(PieceTest, queenMoves) { // 27 possible moved (rook and bishop moves)
    sf::Texture empty;
    Piece queen(PieceType::QUEEN, PieceColor::WHITE, empty);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[3][3] = &queen;
    EXPECT_EQ(moves.size(), 27);

    std::vector<sf::Vector2i> moves = queen.getQueenMoves(board, {3,3});
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{0,3}), moves.end()); // rook-like (straight up)
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{7,7}), moves.end()); // bishop-like (diagnol bottom right)
}

TEST(PieceTest, kingMoves) { // places king in the middle and that it has 8 possible moves
    sf::Texture empty;
    Piece king(PieceType::KING, PieceColor::WHITE, empty);
    std::vector<std::vector<Piece*>> board = createEmptyBoardPtrs();
    board[4][4] = &king;

    std::vector<sf::Vector2i> moves = king.getKingMoves(board, {4,4});
    EXPECT_EQ(moves.size(), 8);

    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{3,3}), moves.end()); // top-left
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{3,4}), moves.end()); // top
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{3,5}), moves.end()); // top-right
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{4,3}), moves.end()); // left
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{4,5}), moves.end()); // right
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{5,3}), moves.end()); // bottom-left
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{5,4}), moves.end()); // bottom
    EXPECT_NE(std::find(moves.begin(), moves.end(), sf::Vector2i{5,5}), moves.end()); // bottom-right
}


// tetsing board //


// testing game //
