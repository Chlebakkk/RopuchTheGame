#include "World.h"
#include <random>

//Lane
Lane::Lane(float y, LaneType laneType, sf::Color color) {
    yPosition = y;
    type = laneType;

    background.setSize({ 800.0f, 50.0f });
    background.setPosition({ 0.0f, yPosition });
    background.setFillColor(color);
}

void Lane::addObstacle(float startX, float speed, float width, sf::Color color) {
    obstacles.emplace_back(startX, yPosition + 5.0f, speed, width, color);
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
World::World() : player(355.0f, 555.0f) {
    isGameOver = false;
    deathShape.setSize({ 50.0f, 50.0f });
    deathShape.setFillColor(sf::Color::Yellow);

    std::random_device rd;
    std::mt19937 gen(rd());

    std::discrete_distribution<> laneTypeDist({ 1, 2, 2 }); //0=trawa (waga 1), 1=droga (waga 2), 2=rzeka (waga 2)
    std::uniform_int_distribution<> carCountDist(1, 3);        // Zawsze od 1 do 3 aut na drodze
    std::uniform_int_distribution<> logCountDist(1, 3);        // Zawsze od 1 do 3 kłód na rzece
    std::uniform_real_distribution<float> speedDist(1.5f, 4.5f); //Prędkość
    std::uniform_real_distribution<float> startOffsetDist(0.0f, 250.0f); //Pozycja start

    for (int i = 0; i < 12; i++) {
        //pas 0 (jako koniec) i pas 11 (jako start)
        if (i == 0 || i == 11) {
            lanes.emplace_back(i * 50.0f, LaneType::Safe, sf::Color(34, 139, 34));
            continue;
        }

        //losowanie- droga czy rzeka
        int laneType = laneTypeDist(gen);
        if (laneType == 0) {
            //bezpieczna trawa
            sf::Color grassColor = (i % 2 == 0) ? sf::Color(46, 160, 46) : sf::Color(34, 139, 34);
            lanes.emplace_back(i * 50.0f, LaneType::Safe, grassColor);
        }
        else if (laneType == 1) {
            //droga
            sf::Color roadColor = (i % 2 == 0) ? sf::Color(50, 50, 50) : sf::Color(80, 80, 80);
            lanes.emplace_back(i * 50.0f, LaneType::Road, roadColor);

            int numCars = carCountDist(gen);
            float laneSpeed = -speedDist(gen);
            float startOffset = startOffsetDist(gen);
            float spacing = 870.0f / numCars;

            for (int j = 0; j < numCars; j++) {
                float carX = startOffset + (j * spacing);
                lanes.back().addObstacle(carX, laneSpeed, 70.0f, sf::Color::Red);
            }
        }
        else {
            //rzeka
            sf::Color riverColor = (i % 2 == 0) ? sf::Color(25, 100, 200) : sf::Color(35, 120, 220);
            lanes.emplace_back(i * 50.0f, LaneType::River, riverColor);

            int numLogs = logCountDist(gen);
            float laneSpeed = speedDist(gen);
            float startOffset = startOffsetDist(gen);
            float logWidth = 140.0f;
            float spacing = (800.0f + logWidth) / numLogs;

            for (int j = 0; j < numLogs; j++) {
                float logX = (startOffset + (j * spacing)) - logWidth;
                lanes.back().addObstacle(logX, laneSpeed, logWidth, sf::Color(139, 69, 19));
            }
        }
    }
}

void World::update() {
    if (isGameOver) {
        return;
    }

    player.update();
    for (auto& lane : lanes) {
        lane.update();
    }

    sf::FloatRect playerBounds = player.getBounds();
    float playerCenterY = playerBounds.position.y + (playerBounds.size.y / 2.0f);

    for (const auto& lane : lanes) {
        if (playerCenterY >= lane.getY() && playerCenterY < lane.getY() + 50.0f) {

            //jeśli to droga: auto = wybuch
            if (lane.getType() == LaneType::Road) {
                if (lane.checkCollision(playerBounds)) {
                    isGameOver = true;
                    deathShape.setFillColor(sf::Color::Yellow);
                    deathShape.setPosition({ playerBounds.position.x - 5.0f, playerBounds.position.y - 5.0f });
                }
            }
            //jeśli to rzeka: brak kłody = utonięcie, kłoda = tratwa
            else if (lane.getType() == LaneType::River) {
                if (lane.checkCollision(playerBounds)) {
                    player.move(lane.getLaneSpeed(), 0.0f); //pływanie

                    //jeśli kłoda wywiezie Ropucha poza prawą krawędź -> koniec
                    sf::FloatRect newBounds = player.getBounds();
                    if (newBounds.position.x < 0.0f || newBounds.position.x + newBounds.size.x > 800.0f) {
                        isGameOver = true;
                        deathShape.setFillColor(sf::Color(sf::Color::Yellow));
                        deathShape.setPosition({ newBounds.position.x - 5.0f, newBounds.position.y - 5.0f });
                    }
                }
                else {
                    //Ropuch utonął
                    isGameOver = true;
                    deathShape.setFillColor(sf::Color(100, 220, 255));
                    deathShape.setPosition({ playerBounds.position.x - 5.0f, playerBounds.position.y - 5.0f });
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
    }
}

void World::handleInput(sf::Keyboard::Key key) {
    if (isGameOver) {
        return;
    }

    player.handleInput(key);
}