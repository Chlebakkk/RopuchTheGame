#pragma once
#include <SFML/Graphics.hpp>

class Obstacle {
private:
    sf::Vector2f position;
    sf::RectangleShape shape;
    float speed;

public:
    Obstacle(float startX, float startY, float spd);
    void update();
    void draw(sf::RenderWindow& window) const;
};