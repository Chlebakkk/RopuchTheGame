#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class GameOver {
private:
    sf::RectangleShape overlay;
    sf::Font font;
    sf::Text titleText;
    sf::Text scoreText;
    sf::Text retryText;

public:
    GameOver();
    void setScore(int score);
    void draw(sf::RenderWindow& window) const;
};