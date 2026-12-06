#pragma once
#include <SFML/Graphics.hpp>

class Obstacle {
private:
    sf::Vector2f position;
    sf::RectangleShape shape;
    float speed;
    float width;

public:
    Obstacle(float startX, float startY, float spd, float w, const sf::Texture* texture);
    void update();
    void moveDown(float dy);
    void draw(sf::RenderWindow& window) const;
    sf::FloatRect getBounds() const;
    float getSpeed() const;
};