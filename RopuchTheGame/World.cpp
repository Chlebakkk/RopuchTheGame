#include "World.h"
#include <random>

Lane::Lane(float y, sf::Color color) {
    yPosition = y;

    background.setSize({ 800.0f, 50.0f });
    background.setPosition({ 0.0f, yPosition });
    background.setFillColor(color);
}

void Lane::addObstacle(float startX, float speed) {
    obstacles.emplace_back(startX, yPosition + 5.0f, speed);
}

void Lane::update() {
    for (auto& obs : obstacles) {
        obs.update();
    }
}

void Lane::draw(sf::RenderWindow& window) const {
    window.draw(background);
    for (const auto& obs : obstacles) {
        obs.draw(window);
    }
}

World::World() : player(355.0f, 555.0f) {
    std::random_device rd;
    std::mt19937 gen(rd());

    std::discrete_distribution<> carCountDist({ 2,1,1,1 }); //ilość aut {2x0, 1x1, 1x2, 1x3}
    std::uniform_real_distribution<> speedDist(1.5f, 4.5f); //Prędkość
    std::uniform_real_distribution<> startOffsetDist(0.0f, 250.0f); //Pozycja start

    for (int i = 0; i < 12; i++) {
        sf::Color color = (i % 2 == 0) ? sf::Color(50, 50, 50) : sf::Color(100, 100, 100);
        lanes.emplace_back(i * 50.0f, color);

        if (i > 0 && i < 11) {
            int numCars = carCountDist(gen);
            if (numCars > 0) {
                float laneSpeed = speedDist(gen);
                float startOffset = startOffsetDist(gen);

                float spacing = 870.0f / numCars;
                for (int j = 0; j < numCars; j++) {
                    float carX = startOffset + (j * spacing);
                    lanes.back().addObstacle(carX, laneSpeed);
                }
            }
        }
    }
}

void World::update() {
    player.update();
    for (auto& lane : lanes) {
        lane.update();
    }
}

void World::draw(sf::RenderWindow& window) const {
    for (const auto& lane : lanes) {
        lane.draw(window);
    }
    player.draw(window); //Stawiam ropucha "na" pasach- taki podział na "warstwy"
}

void World::handleInput(sf::Keyboard::Key key) {
    player.handleInput(key);
}