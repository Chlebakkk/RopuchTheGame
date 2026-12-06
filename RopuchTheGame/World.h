#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "Obstacles.h"
#include "Ropuch.h"

enum class LaneType {
    Safe,
    Road,
    River
};

class Lane {
private:
    float yPosition;
    LaneType type;
    sf::RectangleShape background;
    std::vector<Obstacle> obstacles;

public:
    Lane(float y, LaneType laneType, sf::Color color);
    void addObstacle(float startX, float speed, float width, const sf::Texture* texture);
    void update();
    void draw(sf::RenderWindow& window) const;

    bool checkCollision(const sf::FloatRect& playerBounds) const;
    LaneType getType() const;
    float getY() const;
    float getLaneSpeed() const;
};

class World {
private:
    std::vector<Lane> lanes;
    Ropuch player;
    bool isGameOver;
    sf::RectangleShape deathShape;
    float deathAnimProgress;

    //tekstury
    sf::Texture ropuchTex;
    sf::Texture carTex;
    sf::Texture logTex;
    sf::Texture explosionTex;
    sf::Texture waterdropTex;

public:
    World();
    void update();
    void draw(sf::RenderWindow& window) const;
    void handleInput(sf::Keyboard::Key key);
};
