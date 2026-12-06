#include "Obstacles.h"

Obstacle::Obstacle(float startX, float startY, float spd, float w, const sf::Texture* texture) {
    position = { startX, startY };
    speed = spd;
    width = w;
    shape.setSize({ width, 40.f });
    shape.setPosition(position);


    if (texture != nullptr) {
        shape.setTexture(texture);
        shape.setFillColor(sf::Color::White);
    }
}

void Obstacle::update() {
    position.x += speed;

    //auta lecą w lewo
    if (speed < 0.0f && position.x < -width) {
        position.x = 800.0f;
    }

    //kłody lecą w prawo
    else if (speed > 0.0f && position.x > 800.0f) {
        position.x = -width;
    }

    shape.setPosition(position);
}

void Obstacle::moveDown(float dy) {
    position.y += dy;
    shape.setPosition(position);
}

void Obstacle::draw(sf::RenderWindow& window) const {
    window.draw(shape);
}

sf::FloatRect Obstacle::getBounds() const {
    return shape.getGlobalBounds();
}

float Obstacle::getSpeed() const {
    return speed;
}