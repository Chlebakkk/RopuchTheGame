#include <iostream>
#include <SFML/Graphics.hpp>
#include <optional>
#include "World.h"

int main() {
    //wymiary gry (800x600)
    sf::RenderWindow window(sf::VideoMode({ 800, 600 }), "Ropuch - Projekt C++");
    window.setFramerateLimit(60); //FPScap

    World gameWorld;

    while (window.isOpen()) {
        //obsługa zdarzeń
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            if (const auto* keyPressed = event->getIf<sf::Event::KeyPressed>()) {
                gameWorld.handleInput(keyPressed->code);
            }
        }

        //zmiana stanu gyr w czasie rzeczywistym
        gameWorld.update();

        window.clear();
        gameWorld.draw(window);
        window.display();
    }

    return 0;
}