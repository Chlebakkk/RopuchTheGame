#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Obstacles.h"
#include "Ropuch.h"

class Lane {
private:
    float yPosition;
    sf::RectangleShape background;
    std::vector<Obstacle> obstacles;

public:
    Lane(float y, sf::Color color);
    void addObstacle(float startX, float speed);
    void update();
    void draw(sf::RenderWindow& window) const;
};

class World {
private:
    std::vector<Lane> lanes;
    Ropuch player;

public:
    World();
    void update();
    void draw(sf::RenderWindow& window) const;
    void handleInput(sf::Keyboard::Key key);
};
