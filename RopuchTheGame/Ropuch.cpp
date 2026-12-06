#include "Ropuch.h"

Ropuch::Ropuch(float startX, float startY) {
    position = { startX, startY };
    speed = 50.0f; //skok

    shape.setSize({ 40.0f, 40.0f }); //grubość ropucha
    shape.setOrigin({ 20.0f, 20.0f });
    shape.setFillColor(sf::Color::Green);
    shape.setPosition(position);
}

void Ropuch::update() {
    currentScale.x += (1.0f - currentScale.x) * 0.22f;
    currentScale.y += (1.0f - currentScale.y) * 0.22f;

    shape.setScale(currentScale);
    shape.setPosition({ position.x + 20.0f, position.y + 20.0f });
}

//chodzenie
void Ropuch::handleInput(sf::Keyboard::Key key) {
    if ((key == sf::Keyboard::Key::W || key == sf::Keyboard::Key::Up) && position.y - speed >= 0.0f) {
        position.y -= speed;
        currentScale = { 1.12f, 1.42f };
    }
    else if ((key == sf::Keyboard::Key::S || key == sf::Keyboard::Key::Down) && position.y + speed < 600.0f) {
        position.y += speed;
        currentScale = { 1.12f, 1.42f };
    }
    else if ((key == sf::Keyboard::Key::A || key == sf::Keyboard::Key::Left) && position.x - speed >= 0.0f) {
        position.x -= speed;
        currentScale = { 1.42f, 1.12f };
    }
    else if ((key == sf::Keyboard::Key::D || key == sf::Keyboard::Key::Right) && position.x + speed < 800.0f) {
        position.x += speed;
        currentScale = { 1.42f, 1.12f };
    }
}

void Ropuch::move(float dx, float dy) {
    position.x += dx;
    position.y += dy;

    //Ropuch blokuje się na krawędziach ekranu
    if (position.x < 0.0f) {
        position.x = 0.0f;
    }
    else if (position.x + 40.0f > 800.0f) {
        position.x = 760.0f;
    }

    shape.setPosition(position);
}

void Ropuch::draw(sf::RenderWindow& window) const {
    window.draw(shape);
}

void Ropuch::setTexture(const sf::Texture* texture) {
    if (texture != nullptr) {
        shape.setTexture(texture);
        shape.setFillColor(sf::Color::White); //żeby nie barwić zdjęcia na zielono
    }
}

sf::FloatRect Ropuch::getBounds() const {
    return sf::FloatRect(position, { 40.0f, 40.0f });
}