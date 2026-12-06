#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <random>
#include <string>
#include "Obstacles.h"
#include "Ropuch.h"
#include "gameover.h"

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
    void moveDown(float dy);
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

    //zmienne do losowania pasów i ich przewijania
    float scrollRemaining;
    int generatedLanesCount;
    std::mt19937 gen;

    //score
    int score;
    int currentProgress;
    sf::Font font;
    sf::Text scoreText;

    //tekstury
    sf::Texture ropuchTex;
    sf::Texture carTex;
    sf::Texture logTex;
    sf::Texture explosionTex;
    sf::Texture waterdropTex;

    //game over
    GameOver gameOverScreen;

    Lane createLane(float y, bool forceSafe = false);

public:
    World();
    void update();
    void draw(sf::RenderWindow& window) const;
    void handleInput(sf::Keyboard::Key key);
    bool isOver() const;
};
