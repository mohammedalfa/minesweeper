#include <iostream>
#include <cctype>
#include <string>
#include <SFML/Graphics.hpp>

using namespace std;

void setText(sf::Text &text, float x, float y) {
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
    text.setPosition(sf::Vector2f(x, y));
}

void whileWelcomeOpen(sf::RenderWindow &welcomeWindow, sf::Event event, string &playerName, sf::Text &welcomeText, sf::Text &promptText, sf::Text &nameText, int width, int height) {

    while (welcomeWindow.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            welcomeWindow.close();
        if (event.type == sf::Event::TextEntered) {
            sf::String nameString = nameText.getString();
            if (event.text.unicode == 13) {
                if (nameString.getSize() < 2)
                    continue;
                playerName = nameString;
                playerName = playerName.substr(0, playerName.size() - 1);
                welcomeWindow.close();
            }
            if (event.text.unicode == '\b') {
                if (nameString.getSize() > 1) {
                    nameString.erase(nameString.getSize() - 2, 1);
                    nameText.setString(nameString);
                }
            } else {
                if (nameString.getSize() > 11) {
                    continue;
                }
                if (isalpha(static_cast<char>(event.text.unicode))) {
                    if (nameString == "|") {
                        char typedChar = static_cast<char>(event.text.unicode);
                        typedChar = static_cast<char>(toupper(typedChar));
                        string typedString(1, typedChar);
                        nameString.insert(nameString.getSize()-1, typedString);
                        nameText.setString(nameString);
                    } else {
                        char typedChar = static_cast<char>(event.text.unicode);
                        typedChar = static_cast<char>(tolower(typedChar));
                        string typedString(1, typedChar);
                        nameString.insert(nameString.getSize()-1, typedString);
                        nameText.setString(nameString);
                    }
                }
            }
            setText(nameText, width/2, height/2 - 45);
        }
    }
    welcomeWindow.draw(welcomeText);
    welcomeWindow.draw(promptText);
    welcomeWindow.draw(nameText);
    welcomeWindow.display();
    welcomeWindow.clear(sf::Color::Blue);
}

void doWelcomeStuff(string &playerName, int width, int height) {
    sf::RenderWindow welcomeWindow;
    sf::Text welcomeText;
    sf::Text promptText;
    sf::Text nameText;
    welcomeWindow.create(sf::VideoMode(width, height), "Minesweeper", sf::Style::Close);
    
    sf::Font font;
    if (!font.loadFromFile("files/font.ttf")) {
        cout << "Could not open font" << endl;
    }

    welcomeText.setFont(font);
    welcomeText.setString("WELCOME TO MINESWEEPER!");
    welcomeText.setCharacterSize(24);
    welcomeText.setFillColor(sf::Color::White);
    welcomeText.setStyle(sf::Text::Bold | sf::Text::Underlined);
    setText(welcomeText, width/2, height/2 - 150);

    promptText.setFont(font);
    promptText.setString("Enter your name:");
    promptText.setCharacterSize(20);
    promptText.setFillColor(sf::Color::White);
    promptText.setStyle(sf::Text::Bold);
    setText(promptText, width/2, height/2 - 75);

    nameText.setFont(font);
    nameText.setString("|");
    nameText.setCharacterSize(18);
    nameText.setFillColor(sf::Color::Yellow);
    nameText.setStyle(sf::Text::Bold);
    setText(nameText, width/2, height/2 - 45);

    while (welcomeWindow.isOpen()) {
        sf::Event event;
        whileWelcomeOpen(welcomeWindow, event, playerName, welcomeText, promptText, nameText, width, height);
    }
}

