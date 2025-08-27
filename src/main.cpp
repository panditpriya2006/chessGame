#include "../include/Game.hpp"
#include <SFML/Graphics.hpp>
#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode({504, 504}), "Chess");
    Game game("Player 1", "Player 2");
    
    sf::Texture boardTexture;
    if (!boardTexture.loadFromFile("images/board0.png")) {
        return EXIT_FAILURE;
    }
    sf::Sprite boardSprite(boardTexture);

    sf::Font font;
    bool fontLoaded = false;
    
    std::vector<std::string> fontPaths = {
        "/System/Library/Fonts/Helvetica.ttc",
        "/System/Library/Fonts/Times.ttc",
        "arial.ttf"
    };
    
    for (const auto& path : fontPaths) {
        if (font.openFromFile(path)) {
            fontLoaded = true;
            std::cout << "Font loaded successfully from: " << path << std::endl;
            break;
        }
    }
    
    if (!fontLoaded) {
        std::cout << "Warning: Could not load any font. Using visual indicators instead.\n";
    }

    bool isDragging = false;
    Piece* draggedPiece = nullptr;
    sf::Vector2i originalPosition;
    std::vector<sf::Vector2i> validMoves;
    bool gameOver = false;
    std::string gameOverMessage = "";

    std::cout << "Chess Game Started!\n";
    std::cout << game.getCurrentPlayer().getName() << " (White) moves first.\n";

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (auto mousePress = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePress->button == sf::Mouse::Button::Left && !gameOver) {
                    sf::Vector2f mousePos = window.mapPixelToCoords(
                        sf::Vector2i(mousePress->position)
                    );
                    
                    sf::Vector2i boardPos(
                        static_cast<int>(mousePos.x / 56),
                        static_cast<int>(mousePos.y / 56)
                    );
                    
                    draggedPiece = game.getBoard().getPieceAt(boardPos);
                    if (draggedPiece && game.isCurrentPlayersPiece(draggedPiece)) {
                        isDragging = true;
                        originalPosition = boardPos;
                        validMoves = game.getBoard().getValidMoves(boardPos);
                    } else if (draggedPiece) {
                        std::cout << "It's " << game.getCurrentPlayer().getName() << "'s turn! "
                                  << "(" << (game.getCurrentPlayer().getColor() == PieceColor::WHITE ? "White" : "Black") 
                                  << ")\n";
                    }
                }
            }

            if (auto mouseRelease = event->getIf<sf::Event::MouseButtonReleased>()) {
                if (mouseRelease->button == sf::Mouse::Button::Left && isDragging && !gameOver) {
                    isDragging = false;
                    
                    sf::Vector2f mousePos = window.mapPixelToCoords(
                        sf::Vector2i(mouseRelease->position)
                    );
                    sf::Vector2i targetPos(
                        static_cast<int>(mousePos.x / 56),
                        static_cast<int>(mousePos.y / 56)
                    );
                    
                    std::string currentPlayerName = game.getCurrentPlayer().getName();
                    std::string currentPlayerColor = (game.getCurrentPlayer().getColor() == PieceColor::WHITE) ? "White" : "Black";
                    
                    if (game.makeMove(originalPosition, targetPos)) {
                        std::cout << currentPlayerName << " (" << currentPlayerColor << ") moved successfully!\n";
                        
                        if (game.isCheckmate()) {
                            gameOver = true;
                            std::string winner = game.getOpponentPlayer().getName();
                            std::string winnerColor = (game.getOpponentPlayer().getColor() == PieceColor::WHITE) ? "White" : "Black";
                            gameOverMessage = "CHECKMATE! " + winner + " (" + winnerColor + ") WINS!";
                            std::cout << "\n" << std::string(50, '=') << "\n";
                            std::cout << gameOverMessage << "\n";
                            std::cout << std::string(50, '=') << "\n";
                        } else if (game.isStalemate()) {
                            gameOver = true;
                            gameOverMessage = "STALEMATE! Game is a draw!";
                            std::cout << "\n" << std::string(50, '=') << "\n";
                            std::cout << gameOverMessage << "\n";
                            std::cout << std::string(50, '=') << "\n";
                        } else {
                            std::cout << "It's now " << game.getCurrentPlayer().getName() 
                                      << "'s (" << (game.getCurrentPlayer().getColor() == PieceColor::WHITE ? "White" : "Black") 
                                      << ") turn.\n";
                        }
                    } else {
                        if (draggedPiece) {
                            draggedPiece->setPosition(sf::Vector2f(
                                originalPosition.x * 56,
                                originalPosition.y * 56
                            ));
                        }
                        std::cout << "Invalid move by " << currentPlayerName << "!\n";
                    }
                    
                    draggedPiece = nullptr;
                    validMoves.clear();
                }
            }
        }
        
        if (isDragging && draggedPiece) {
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            draggedPiece->setPosition(mousePos - sf::Vector2f(28, 28));
        }

        window.clear();
        window.draw(boardSprite);
        game.getBoard().draw(window);
        
        for (const auto& move : validMoves) {
            sf::CircleShape circle(10);
            circle.setFillColor(sf::Color(0, 255, 0, 128));
            circle.setPosition(sf::Vector2f(move.x * 56 + 18, move.y * 56 + 18));
            window.draw(circle);
        }

        if (fontLoaded) {
            sf::Text displayText(font);
            
            if (gameOver) {
                displayText.setString(gameOverMessage);
                displayText.setCharacterSize(24);
                displayText.setFillColor(sf::Color::Red);
                
                sf::FloatRect textBounds = displayText.getLocalBounds();
                displayText.setPosition(sf::Vector2f(
                    (504 - textBounds.size.x) / 2,
                    (504 - textBounds.size.y) / 2
                ));
                
                sf::RectangleShape textBg;
                textBg.setSize(sf::Vector2f(textBounds.size.x + 20, textBounds.size.y + 20));
                textBg.setPosition(sf::Vector2f(
                    displayText.getPosition().x - 10,
                    displayText.getPosition().y - 10
                ));
                textBg.setFillColor(sf::Color(0, 0, 0, 200));
                textBg.setOutlineColor(sf::Color::Red);
                textBg.setOutlineThickness(3);
                
                window.draw(textBg);
                window.draw(displayText);
            } else {
                std::string turnString = game.getCurrentPlayer().getName() + " (" + 
                                       (game.getCurrentPlayer().getColor() == PieceColor::WHITE ? "White" : "Black") + ")";
                displayText.setString(turnString);
                displayText.setCharacterSize(20);
                displayText.setFillColor(sf::Color::White);
                displayText.setPosition(sf::Vector2f(10, 10));
                
                sf::RectangleShape textBg;
                sf::FloatRect textBounds = displayText.getLocalBounds();
                textBg.setSize(sf::Vector2f(textBounds.size.x + 10, textBounds.size.y + 10));
                textBg.setPosition(sf::Vector2f(5, 5));
                textBg.setFillColor(sf::Color(0, 0, 0, 128));
                
                window.draw(textBg);
                window.draw(displayText);
            }
        } else {
            if (gameOver) {
                sf::RectangleShape gameOverIndicator;
                gameOverIndicator.setSize(sf::Vector2f(400, 60));
                gameOverIndicator.setPosition(sf::Vector2f(52, 222));
                gameOverIndicator.setFillColor(sf::Color(255, 0, 0, 200));
                gameOverIndicator.setOutlineColor(sf::Color::White);
                gameOverIndicator.setOutlineThickness(3);
                window.draw(gameOverIndicator);
            } else {
                sf::RectangleShape turnIndicator;
                turnIndicator.setSize(sf::Vector2f(120, 30));
                turnIndicator.setPosition(sf::Vector2f(10, 10));
                
                if (game.getCurrentPlayer().getColor() == PieceColor::WHITE) {
                    turnIndicator.setFillColor(sf::Color(255, 255, 255, 180));
                    turnIndicator.setOutlineColor(sf::Color::Black);
                } else {
                    turnIndicator.setFillColor(sf::Color(50, 50, 50, 180));
                    turnIndicator.setOutlineColor(sf::Color::White);
                }
                turnIndicator.setOutlineThickness(2);
                window.draw(turnIndicator);
            }
        }
        
        window.display();
    }
    
    return 0;
}