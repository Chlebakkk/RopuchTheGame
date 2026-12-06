#include "gameover.h"
#include <iostream>

GameOver::GameOver() : titleText(font), scoreText(font), retryText(font) {
    overlay.setSize({ 800.0f, 600.0f });
    overlay.setFillColor(sf::Color(0, 0, 0, 140));

    if (!font.openFromFile("arial.ttf") && !font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Blad: Nie udalo sie zaladowac czcionki w GameOver!\n";
    }

    titleText.setString("GAME OVER");
    titleText.setCharacterSize(56);
    titleText.setFillColor(sf::Color(235, 60, 60));
    titleText.setOutlineColor(sf::Color::Black);
    titleText.setOutlineThickness(3.0f);
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin({ titleBounds.position.x + titleBounds.size.x / 2.0f, titleBounds.position.y + titleBounds.size.y / 2.0f });
    titleText.setPosition({ 400.0f, 210.0f });

    scoreText.setCharacterSize(32);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setOutlineColor(sf::Color::Black);
    scoreText.setOutlineThickness(2.0f);
    scoreText.setPosition({ 400.0f, 285.0f });
    setScore(0);

    retryText.setString("Retry (R)");
    retryText.setCharacterSize(28);
    retryText.setFillColor(sf::Color::Yellow);
    retryText.setOutlineColor(sf::Color::Black);
    retryText.setOutlineThickness(2.0f);
    sf::FloatRect retryBounds = retryText.getLocalBounds();
    retryText.setOrigin({ retryBounds.position.x + retryBounds.size.x / 2.0f, retryBounds.position.y + retryBounds.size.y / 2.0f });
    retryText.setPosition({ 400.0f, 345.0f });
}

void GameOver::setScore(int score) {
    scoreText.setString("Score: " + std::to_string(score));
    sf::FloatRect scoreBounds = scoreText.getLocalBounds();
    scoreText.setOrigin({ scoreBounds.position.x + scoreBounds.size.x / 2.0f, scoreBounds.position.y + scoreBounds.size.y / 2.0f });
}

void GameOver::draw(sf::RenderWindow& window) const {
    window.draw(overlay);
    window.draw(titleText);
    window.draw(scoreText);
    window.draw(retryText);
}