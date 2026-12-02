#include "Obstacles.h"

Obstacle::Obstacle(float startX, float startY, float spd) {
    position = { startX, startY };
    speed = spd;
    shape.setSize({ 70.0f, 40.f });
    shape.setFillColor(sf::Color::Red);
    shape.setPosition(position);
}

void Obstacle::update() {
    position.x -= speed;

    if (position.x < -70.0f) {
        position.x = 800.0f;
    }
    shape.setPosition(position);
}

void Obstacle::draw(sf::RenderWindow& window) const {
    window.draw(shape);
}