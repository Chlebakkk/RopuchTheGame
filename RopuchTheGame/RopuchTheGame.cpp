#include <iostream>
#include <SFML/Graphics.hpp>
#include <optional>
#include "World.h"
#include <memory>
#include "Menu.h"

enum class GameState {
    Menu,
    Playing
};

int main() {
    //wymiary gry (800x600)
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Ropuch - Projekt C++");
    window.setFramerateLimit(60); //FPScap

    GameState state = GameState::Menu;
    Menu menu;
    std::unique_ptr<World> gameWorld;

    while (window.isOpen()) {
        //obsługa zdarzeń
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                if (state == GameState::Menu) {
                    MenuAction action = menu.handleInput(keyPressed->code);
                    if (action == MenuAction::Play) {
                        gameWorld = std::make_unique<World>();
                        state = GameState::Playing;
                    }
                    else if (action == MenuAction::Exit) {
                        window.close();
                    }
                }
                else if (state == GameState::Playing) {
                    if (keyPressed->code == sf::Keyboard::Key::Escape) {
                        state = GameState::Menu;
                    }
                    else if (keyPressed->code == sf::Keyboard::Key::R && gameWorld && gameWorld->isOver()) {
                        gameWorld = std::make_unique<World>();
                    }
                    else if (gameWorld) {
                        gameWorld->handleInput(keyPressed->code);
                    }
                }
            }
        }

        //zmiana stanu gyr w czasie rzeczywistym
        if (state == GameState::Playing && gameWorld) {
            gameWorld->update();
        }
        window.clear();
        if (state == GameState::Menu) {
            menu.draw(window);
        }
        else if (state == GameState::Playing && gameWorld) {
            gameWorld->draw(window);
        }
        window.display();
    }

    return 0;
}