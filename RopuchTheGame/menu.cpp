#include "Menu.h"
#include <iostream>

Menu::Menu() : titleText(font) {
    selectedIndex = 0;

    background.setSize({ 800.0f, 600.0f });
    background.setFillColor(sf::Color(25, 65, 30));

    if (!font.openFromFile("arial.ttf") && !font.openFromFile("C:/Windows/Fonts/arial.ttf")) {
        std::cerr << "Blad: Nie udalo sie zaladowac czcionki w menu!\n";
    }

    titleText.setString("ROPUCH THE GAME");
    titleText.setCharacterSize(52);
    titleText.setFillColor(sf::Color(120, 230, 90));
    titleText.setOutlineColor(sf::Color::Black);
    titleText.setOutlineThickness(3.0f);

    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setOrigin({ titleBounds.position.x + titleBounds.size.x / 2.0f, titleBounds.position.y + titleBounds.size.y / 2.0f });
    titleText.setPosition({ 400.0f, 160.0f });

    std::vector<sf::String> labels = { L"GRAJ", L"WYJDZ" };
    for (size_t i = 0; i < labels.size(); i++) {
        sf::Text item(font);
        item.setString(labels[i]);
        item.setCharacterSize(34);
        item.setOutlineColor(sf::Color::Black);
        item.setOutlineThickness(2.0f);

        sf::FloatRect itemBounds = item.getLocalBounds();
        item.setOrigin({ itemBounds.position.x + itemBounds.size.x / 2.0f, itemBounds.position.y + itemBounds.size.y / 2.0f });
        item.setPosition({ 400.0f, 310.0f + static_cast<float>(i) * 70.0f });

        options.push_back(item);
    }

    updateSelection();
}

void Menu::updateSelection() {
    for (size_t i = 0; i < options.size(); i++) {
        if (static_cast<int>(i) == selectedIndex) {
            options[i].setFillColor(sf::Color::Yellow);
            options[i].setScale({ 1.15f, 1.15f });
        }
        else {
            options[i].setFillColor(sf::Color::White);
            options[i].setScale({ 1.0f, 1.0f });
        }
    }
}

MenuAction Menu::handleInput(sf::Keyboard::Key key) {
    if (key == sf::Keyboard::Key::W || key == sf::Keyboard::Key::Up) {
        selectedIndex = (selectedIndex - 1 + static_cast<int>(options.size())) % static_cast<int>(options.size());
        updateSelection();
    }
    else if (key == sf::Keyboard::Key::S || key == sf::Keyboard::Key::Down) {
        selectedIndex = (selectedIndex + 1) % static_cast<int>(options.size());
        updateSelection();
    }
    else if (key == sf::Keyboard::Key::Enter || key == sf::Keyboard::Key::Space) {
        if (selectedIndex == 0) return MenuAction::Play;
        if (selectedIndex == 1) return MenuAction::Exit;
    }

    return MenuAction::None;
}

void Menu::draw(sf::RenderWindow& window) const {
    window.draw(background);
    window.draw(titleText);
    for (const auto& option : options) {
        window.draw(option);
    }
}