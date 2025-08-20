#include "Board.hpp"
#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode({504, 504}), "Chess");
    Board board;
    
    // Load board texture - changed to board.png
    sf::Texture boardTexture;
    if (!boardTexture.loadFromFile("images/board0.png")) {  // Changed to board.png
        return EXIT_FAILURE;
    }
    sf::Sprite boardSprite(boardTexture);


    // Game state
    bool isDragging = false;
    sf::Sprite* draggedPiece = nullptr;
    sf::Vector2f oldPos;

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
                    
                    for (auto& piece : board.getPieceSprites()) {
                        if (piece.getGlobalBounds().contains(mousePos)) {
                            isDragging = true;
                            draggedPiece = &piece;
                            oldPos = piece.getPosition();
                            break;
                        }
                    }
                }
            }

            // Piece dropping
            if (auto mouseRelease = event->getIf<sf::Event::MouseButtonReleased>()) {
                if (mouseRelease->button == sf::Mouse::Button::Left && isDragging) {
                    isDragging = false;
                    draggedPiece = nullptr;
                }
            }
        }

        // Update dragged piece
        if (isDragging && draggedPiece) {
            sf::Vector2f mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
            draggedPiece->setPosition(mousePos - sf::Vector2f(28, 28));
        }

        // Drawing
        window.clear();
        window.draw(boardSprite);
        board.draw(window);
        window.display();
    }

    return 0;
}