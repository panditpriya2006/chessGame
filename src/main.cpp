#include "../include/Game.hpp"
#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode({504, 504}), "Chess");
    Game game("Player 1", "Player 2");
    
    // Load board texture
    sf::Texture boardTexture;
    if (!boardTexture.loadFromFile("images/board0.png")) {
        return EXIT_FAILURE;
    }
    sf::Sprite boardSprite(boardTexture);

    // Game state
    bool isDragging = false;
    Piece* draggedPiece = nullptr;
    sf::Vector2i originalPosition;
    std::vector<sf::Vector2i> validMoves;

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            // Window close
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            // Piece dragging
            if (auto mousePress = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mousePress->button == sf::Mouse::Button::Left) {
                    sf::Vector2f mousePos = window.mapPixelToCoords(
                        sf::Vector2i(mousePress->position)
                    );
                    
                    // Convert mouse position to board coordinates
                    sf::Vector2i boardPos(
                        static_cast<int>(mousePos.x / 56),
                        static_cast<int>(mousePos.y / 56)
                    );
                    
                    // Get piece at this position
                    draggedPiece = game.getBoard().getPieceAt(boardPos);
                    if (draggedPiece && game.isCurrentPlayersPiece(draggedPiece)) {
                        isDragging = true;
                        originalPosition = boardPos;
                        validMoves = game.getBoard().getValidMoves(boardPos);
                    }
                }
            }

            // Piece dropping
            if (auto mouseRelease = event->getIf<sf::Event::MouseButtonReleased>()) {
                if (mouseRelease->button == sf::Mouse::Button::Left && isDragging) {
                    isDragging = false;
                    
                    sf::Vector2f mousePos = window.mapPixelToCoords(
                        sf::Vector2i(mouseRelease->position)
                    );
                    sf::Vector2i targetPos(
                        static_cast<int>(mousePos.x / 56),
                        static_cast<int>(mousePos.y / 56)
                    );
                    
                    // Try to move the piece
                    if (!game.makeMove(originalPosition, targetPos)) {
                        // if move invalid, reset piece position
                        if (draggedPiece) {
                            draggedPiece->setPosition(sf::Vector2f(
                                originalPosition.x * 56,
                                originalPosition.y * 56
                            ));
                        }
                    }
                    
                    draggedPiece = nullptr;
                    validMoves.clear();
                }
            }
        }

      
        if (isDragging && draggedPiece) {
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            draggedPiece->setPosition(mousePos - sf::Vector2f(28, 28)); // Center on cursor
        }

        // Drawing
        window.clear();
        window.draw(boardSprite);
        game.getBoard().draw(window);
        
        for (const auto& move : validMoves) {
            sf::CircleShape circle(10);
            circle.setFillColor(sf::Color(0, 255, 0, 128)); 
            circle.setPosition(sf::Vector2f(move.x * 56 + 18, move.y * 56 + 18));
            window.draw(circle);
        }
        
        window.display();
    }

    return 0;
}
