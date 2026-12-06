#include "World.h"
#include <iostream>
#include <random>

//Lane
Lane::Lane(float y, LaneType laneType, sf::Color color) {
    yPosition = y;
    type = laneType;

    background.setSize({ 800.0f, 50.0f });
    background.setPosition({ 0.0f, yPosition });
    background.setFillColor(color);
}

void Lane::addObstacle(float startX, float speed, float width, const sf::Texture* texture) {
    obstacles.emplace_back(startX, yPosition + 5.0f, speed, width, texture);
}

void Lane::update() {
    for (auto& obs : obstacles) {
        obs.update();
    }
}

void Lane::moveDown(float dy) {
    yPosition += dy;
    background.setPosition({ 0.0f, yPosition });
    for (auto& obs : obstacles) {
        obs.moveDown(dy);
    }
}

void Lane::draw(sf::RenderWindow& window) const {
    window.draw(background);
    for (const auto& obs : obstacles) {
        obs.draw(window);
    }
}

bool Lane::checkCollision(const sf::FloatRect& playerBounds) const {
    for (const auto& obs : obstacles) {
        if (obs.getBounds().findIntersection(playerBounds).has_value()) {
            return true;
        }
    }
    return false;
}

LaneType Lane::getType() const {
    return type;
}

float Lane::getY() const {
    return yPosition;
}

float Lane::getLaneSpeed() const {
    if (obstacles.empty()) return 0.0f;
    return obstacles[0].getSpeed();
}

//World
//generowanie pasów
Lane World::createLane(float y, bool forceSafe) {
    bool isEven = (generatedLanesCount % 2 == 0);
    generatedLanesCount++;

    if (forceSafe) {
        sf::Color grassColor = isEven ? sf::Color(34, 139, 34) : sf::Color(46, 160, 46);
        return Lane(y, LaneType::Safe, grassColor);
    }

    std::discrete_distribution<> laneTypeDist({ 1, 2, 2 });
    std::uniform_int_distribution<> carCountDist(1, 3);
    std::uniform_int_distribution<> logCountDist(1, 3);
    std::uniform_real_distribution<float> speedDist(1.5f, 4.5f);
    std::uniform_real_distribution<float> startOffsetDist(0.0f, 250.0f);

    int laneType = laneTypeDist(gen);

    if (laneType == 0) {
        sf::Color grassColor = isEven ? sf::Color(34, 139, 34) : sf::Color(46, 160, 46);
        return Lane(y, LaneType::Safe, grassColor);
    }
    else if (laneType == 1) {
        sf::Color roadColor = isEven ? sf::Color(50, 50, 50) : sf::Color(80, 80, 80);
        Lane lane(y, LaneType::Road, roadColor);

        int numCars = carCountDist(gen);
        float laneSpeed = -speedDist(gen);
        float startOffset = startOffsetDist(gen);
        float spacing = 870.0f / numCars;

        for (int j = 0; j < numCars; j++) {
            float carX = startOffset + (j * spacing);
            lane.addObstacle(carX, laneSpeed, 70.0f, &carTex);
        }
        return lane;
    }
    else {
        sf::Color riverColor = isEven ? sf::Color(25, 100, 200) : sf::Color(35, 120, 220);
        Lane lane(y, LaneType::River, riverColor);

        int numLogs = logCountDist(gen);
        float laneSpeed = speedDist(gen);
        float startOffset = startOffsetDist(gen);
        float logWidth = 140.0f;
        float spacing = (800.0f + logWidth) / numLogs;

        for (int j = 0; j < numLogs; j++) {
            float logX = (startOffset + (j * spacing)) - logWidth;
            lane.addObstacle(logX, laneSpeed, logWidth, &logTex);
        }
        return lane;
    }
}

World::World() : player(355.0f, 555.0f), scoreText(font), gen(std::random_device{}()) {
    isGameOver = false;
    deathAnimProgress = 0.0f;
    scrollRemaining = 0.0f;
    generatedLanesCount = 0;
    score = 0;
    currentProgress = 0;

    deathShape.setSize({ 60.0f, 60.0f });
    deathShape.setOrigin({ 30.0f, 30.0f });
    deathShape.setFillColor(sf::Color::White);

    //załadowanie tekstur
    if (!ropuchTex.loadFromFile("ropuch.jpg") ||
        !carTex.loadFromFile("car.jpg") ||
        !logTex.loadFromFile("log.jpg") ||
        !explosionTex.loadFromFile("explosion.jpg") ||
        !waterdropTex.loadFromFile("waterdrop.jpg")) {
        std::cerr << "Blad: Nie udalo sie zaladowac ktoregos pliku graficznego!\n";
    }

    player.setTexture(&ropuchTex);

    if (!font.openFromFile("arial.ttf") && !font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Blad: Nie znaleziono czcionki!\n";
    }

    scoreText.setCharacterSize(22);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setOutlineColor(sf::Color::Black);
    scoreText.setOutlineThickness(2.0f);
    scoreText.setPosition({ 15.0f, 562.0f });
    scoreText.setString("Score: 0");

    for (int i = -1; i < 12; i++) {
        bool isStartLane = (i == 11);
        lanes.push_back(createLane(i * 50.0f, isStartLane));
    }
}

//pętla wszystkigo (logiki gry)
void World::update() {
    if (isGameOver) {
        if (deathAnimProgress == 0.0f) {
            gameOverScreen.setScore(score);
        }

        if (deathAnimProgress < 1.0f) {
            deathAnimProgress += 0.05f;
            if (deathAnimProgress > 1.0f) {
                deathAnimProgress = 1.0f;
            }

            float scale = 1.0f;
            if (deathAnimProgress < 0.4f) {
                float t = deathAnimProgress / 0.4f;
                scale = 0.5f + (1.0f * t);
            }
            else {
                float t = (deathAnimProgress - 0.4f) / 0.6f;
                scale = 1.5f - (0.5f * t);
            }
            deathShape.setScale({ scale, scale });
        }
        return;
    }

    //płynne przewijanie świata w dół
    if (scrollRemaining > 0.0f) {
        float step = 6.25f;
        if (step > scrollRemaining) {
            step = scrollRemaining;
        }
        scrollRemaining -= step;

        player.move(0.0f, step);
        for (auto& lane : lanes) {
            lane.moveDown(step);
        }

        if (!lanes.empty() && lanes.back().getY() >= 600.0f) {
            lanes.pop_back();
            float newTopY = lanes.front().getY() - 50.0f;
            lanes.insert(lanes.begin(), createLane(newTopY, false));
        }
    }

    player.update();
    for (auto& lane : lanes) {
        lane.update();
    }

    sf::FloatRect playerBounds = player.getBounds();
    float playerCenterY = playerBounds.position.y + (playerBounds.size.y / 2.0f);

    for (const auto& lane : lanes) {
        if (playerCenterY >= lane.getY() && playerCenterY < lane.getY() + 50.0f) {

            if (lane.getType() == LaneType::Road) {
                if (lane.checkCollision(playerBounds)) {
                    isGameOver = true;
                    deathAnimProgress = 0.0f;
                    deathShape.setScale({ 0.5f, 0.5f });
                    deathShape.setTexture(&explosionTex);
                    deathShape.setPosition({ playerBounds.position.x + 20.0f, playerBounds.position.y + 20.0f });
                }
            }
            else if (lane.getType() == LaneType::River) {
                if (lane.checkCollision(playerBounds)) {
                    player.move(lane.getLaneSpeed(), 0.0f);
                }
                else {
                    isGameOver = true;
                    deathAnimProgress = 0.0f;
                    deathShape.setScale({ 0.5f, 0.5f });
                    deathShape.setTexture(&waterdropTex);
                    deathShape.setPosition({ playerBounds.position.x + 20.0f, playerBounds.position.y + 20.0f });
                }
            }
            break;
        }
    }
}

void World::draw(sf::RenderWindow& window) const {
    for (const auto& lane : lanes) {
        lane.draw(window);
    }
    player.draw(window); //Stawiam ropucha "na" pasach- taki podział na "warstwy"

    if (isGameOver) {
        window.draw(deathShape);
        gameOverScreen.draw(window); //"nakładka" gameover
    }

    else {
        window.draw(scoreText);
    }
}

bool World::isOver() const {
    return isGameOver;
}

void World::handleInput(sf::Keyboard::Key key) {
    if (isGameOver) {
        return;
    }

    float oldY = player.getBounds().position.y;
    player.handleInput(key);
    float newY = player.getBounds().position.y;

    if ((key == sf::Keyboard::Key::W || key == sf::Keyboard::Key::Up) && newY < oldY) {
        currentProgress++;
        if (currentProgress > score) {
            score = currentProgress;
            scoreText.setString("Score: " + std::to_string(score));
        }

        if (newY < 305.0f) {
            scrollRemaining += 50.0f;
        }
    }
    else if ((key == sf::Keyboard::Key::S || key == sf::Keyboard::Key::Down) && newY > oldY) {
        currentProgress--;
    }
}