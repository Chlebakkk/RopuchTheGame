#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

enum class MenuAction {
    None,
    Play,
    Exit
};

class Menu {
private:
    sf::Font font;
    sf::Text titleText;
    std::vector<sf::Text> options;
    int selectedIndex;
    sf::RectangleShape background;

    void updateSelection();

public:
    Menu();
    MenuAction handleInput(sf::Keyboard::Key key);
    void draw(sf::RenderWindow& window) const;
};
