#include <SFML/Graphics.hpp>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>

struct LeaderboardEntry {
    int seconds;
    std::string name;

    bool operator<(const LeaderboardEntry& other) const {
        return seconds < other.seconds;
    }
};

int parseTimeString(const std::string& time) {
    int min = std::stoi(time.substr(0, 2));
    int sec = std::stoi(time.substr(3, 2));
    return min * 60 + sec;
}

std::string formatTime(int totalSeconds) {
    int min = totalSeconds / 60;
    int sec = totalSeconds % 60;
    std::string minStr;
    if (min < 10)
        minStr = "0" + std::to_string(min);
    else
        minStr = std::to_string(min);
    
    std::string secStr;
    if (sec < 10)
        secStr = "0" + std::to_string(sec);
    else
        secStr = std::to_string(sec);
    
    return minStr + ":" + secStr;
}

std::vector<std::string> readLeaderboard() {
    std::ifstream file("files/leaderboard.txt");
    std::string line;
    std::vector<std::string> entries;
    while (std::getline(file, line)) {
        if (!line.empty())
            entries.push_back(line);
    }
    return entries;
}

void writeLeaderboard(const std::vector<std::string>& entries) {
    std::ofstream file("files/leaderboard.txt", std::ios::trunc);
    for (int i = 0; i < entries.size(); i++)
        file << entries.at(i) << "\n";
}

std::vector<std::string> updateLeaderboard(int playerTime, const std::string& playerName) {
    auto old = readLeaderboard();
    std::vector<LeaderboardEntry> entries;

    for (int i = 0; i < old.size(); i++) {
        std::stringstream ss(old.at(i));
        std::string time, name;
        std::getline(ss, time, ',');
        std::getline(ss, name);
        entries.push_back({parseTimeString(time), name});
    }

    std::string markedName = playerName + "*";
    entries.push_back({playerTime, markedName});

    std::sort(entries.begin(), entries.end());
    if (entries.size() > 5) entries.resize(5);

    std::vector<std::string> newEntries;
    for (int i = 0; i < entries.size(); i++) {
        std::string name = entries.at(i).name;
        if (name.back() == '*') {
            name.pop_back();
        }
        newEntries.push_back(formatTime(entries.at(i).seconds) + ", " + name);
    }

    writeLeaderboard(newEntries); 

    std::vector<std::string> displayEntries;
    for (int i = 0; i < entries.size(); i++) {
        displayEntries.push_back(formatTime(entries.at(i).seconds) + ", " + entries.at(i).name);
    }

    return displayEntries;
}



void showLeaderboardWindow(sf::Font& font, int width, int height) {
    sf::RenderWindow leaderboardWindow(sf::VideoMode(width, height), "Minesweeper", sf::Style::Close);

    std::ifstream file("files/leaderboard.txt");
    std::ostringstream contentStream;
    std::string line;
    
    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string time, name;
    
        if (std::getline(iss, time, ',') && std::getline(iss >> std::ws, name)) {
            contentStream << time << "\t" << name << "\n\n";
        }
    }

    sf::Text title;
    title.setFont(font);
    title.setString("LEADERBOARD");
    title.setCharacterSize(20);
    title.setFillColor(sf::Color::White);
    title.setStyle(sf::Text::Bold | sf::Text::Underlined);

    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin(titleBounds.width / 2, titleBounds.height / 2);
    title.setPosition(width / 2.0f, height / 2.0f - 120);

    sf::Text content;
    content.setFont(font);
    content.setString(contentStream.str());
    content.setCharacterSize(18);
    content.setFillColor(sf::Color::White);

    sf::FloatRect contentBounds = content.getLocalBounds();
    content.setOrigin(contentBounds.width / 2, contentBounds.height / 2);
    content.setPosition(width / 2.0f, height / 2.0f + 20);

    leaderboardWindow.clear(sf::Color::Blue);

    while (leaderboardWindow.isOpen()) {
        sf::Event event;
        while (leaderboardWindow.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                leaderboardWindow.close();
        }

        leaderboardWindow.clear(sf::Color::Blue); 
        leaderboardWindow.draw(title);
        leaderboardWindow.draw(content);
        leaderboardWindow.display();
    }
}
