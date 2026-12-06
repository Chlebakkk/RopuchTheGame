#pragma once
#include <SFML/Graphics.hpp>

class Ropuch {
private:
    sf::Vector2f position;
    sf::RectangleShape shape; //kwadratowy ropuch xd
    float speed;
    sf::Vector2f currentScale;

public:
    Ropuch(float startX, float startY);
    void setTexture(const sf::Texture* texture);
    void update();
    void handleInput(sf::Keyboard::Key key);
    void move(float dx, float dy);
    void draw(sf::RenderWindow& window) const;
    sf::FloatRect getBounds() const;
};