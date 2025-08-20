#include <SFML/Graphics.hpp>
#include <chrono>
#include <thread>
#include "gameLogic.h"
#include "leaderboardWindow.h"

void revealAdjacent(Board& board, int row, int col) {
    Tile* current = board.getTile(row, col);
    if (!current || current->isMine() || current->isFlagged() || current->isRevealed())
        return;

    current->reveal();

    if (current->getAdjacentMines() > 0)
        return;

    const int dir[8][2] = {{-1,-1},{-1,0},{-1,1},
                           { 0,-1},       { 0,1},
                           { 1,-1},{ 1,0},{ 1,1}};
    for (int d = 0; d < 8; ++d) {
        int r = row + dir[d][0];
        int c = col + dir[d][1];
        revealAdjacent(board, r, c);
    }
}

bool checkWin(Board& board) {
    for (int i = 0; i < board.getRowCount(); ++i) {
        for (int j = 0; j < board.getColCount(); ++j) {
            Tile* t = board.getTile(i, j);
            if (!t->isMine() && !t->isRevealed())
                return false;
        }
    }
    return true;
}

void doGameStuff(int mineCount, int width, int height, int rowCount, int colCount, string& playerName) {
    auto start_time = std::chrono::system_clock::now();

    Board board(rowCount, colCount);
    board.placeMines(mineCount);
    board.setupNeighbors();
    board.calculateAdjacentMines();
    bool gameOver = false;
    bool gameWon = false;

    sf::Font font;
    if (!font.loadFromFile("files/font.ttf")) {
        std::cout << "Could not load font!" << std::endl;
    }

    sf::RenderWindow gameWindow;
    gameWindow.create(sf::VideoMode(width, height), "Minesweeper", sf::Style::Close);
    
    sf::Texture mine_t;
    if (!mine_t.loadFromFile("files/images/mine.png")) {
        std::cout << "Could not load mine texture!" << std::endl;
    }
    sf::Sprite mine_s;
    mine_s.setTexture(mine_t);

    sf::Texture tile_h_t;
    if (!tile_h_t.loadFromFile("files/images/tile_hidden.png")) {
        std::cout << "Could not load hidden tile texture!" << std::endl;
    }

    sf::Texture tile_r_t;
    if (!tile_r_t.loadFromFile("files/images/tile_revealed.png")) {
        std::cout << "Could not load revealed tile texture!" << std::endl;
    }

    sf::Texture flag_t;
    if (!flag_t.loadFromFile("files/images/flag.png")) {
        std::cout << "Could not load flag texture!" << std::endl;
    }
    sf::Sprite flag_s;
    flag_s.setTexture(flag_t);

    sf::Texture number_n_t;
    vector<sf::Texture> numbers_t;
    for (int i = 0; i < 8; i++) {
        sf::Texture number_t;
        if(!number_t.loadFromFile("files/images/number_" + std::to_string(i+1) + ".png")) {
            std::cout << "Could not load number " + std::to_string(i+1) + " texture!" << std::endl;
        }
        numbers_t.push_back(number_t);
    }
    vector<sf::Sprite> numbers_s;
    for (int i = 0; i < 8; i++) {
        sf::Sprite number_s;
        number_s.setTexture(numbers_t.at(i));
        numbers_s.push_back(number_s);
    }

    sf::Texture face_happy_t;
    if (!face_happy_t.loadFromFile("files/images/face_happy.png")) {
        std::cout << "Could not load happy face texture!" << std::endl;
    }
    sf::Sprite face_happy_s;
    face_happy_s.setTexture(face_happy_t);
    face_happy_s.setPosition(sf::Vector2f( (colCount / 2.0 * 32 - 32), (32 * (rowCount + 0.5)) ));

    sf::Texture face_win_t;
    if (!face_win_t.loadFromFile("files/images/face_win.png")) {
        std::cout << "Could not load face win texture!" << std::endl;
    }
    sf::Sprite face_win_s;
    face_win_s.setTexture(face_win_t);
    face_win_s.setPosition(sf::Vector2f( (colCount / 2.0 * 32 - 32), (32 * (rowCount + 0.5)) ));


    sf::Texture face_lose_t;
    if (!face_lose_t.loadFromFile("files/images/face_lose.png")) {
        std::cout << "Could not load face lose texture!" << std::endl;
    }
    sf::Sprite face_lose_s;
    face_lose_s.setTexture(face_lose_t);
    face_lose_s.setPosition(sf::Vector2f( (colCount / 2.0 * 32 - 32), (32 * (rowCount + 0.5)) ));


    sf::Texture digits_t;
    if (!digits_t.loadFromFile("files/images/digits.png")) {
        std::cout << "Could not load digits texture!" << std::endl;
    }
    sf::Sprite digits_1s_s;
    digits_1s_s.setTexture(digits_t);
    sf::Sprite digits_2s_s;
    digits_2s_s.setTexture(digits_t);
    sf::Sprite digits_1m_s;
    digits_1m_s.setTexture(digits_t);
    sf::Sprite digits_2m_s;
    digits_2m_s.setTexture(digits_t);
    
    sf::Sprite mine_digit1_s;
    mine_digit1_s.setTexture(digits_t);
    sf::Sprite mine_digit2_s;
    mine_digit2_s.setTexture(digits_t);
    sf::Sprite mine_digit3_s;
    mine_digit3_s.setTexture(digits_t);
    sf::Sprite mine_digitn_s;
    mine_digitn_s.setTexture(digits_t);

    sf::Texture debug_t;
    if (!debug_t.loadFromFile("files/images/debug.png")) {
        std::cout << "Could not load debug texture!" << std::endl;
    }
    sf::Sprite debug_s;
    debug_s.setTexture(debug_t);
    debug_s.setPosition(sf::Vector2f( (colCount * 32 - 304), (32 * (rowCount + 0.5)) ));


    sf::Texture pause_t;
    if (!pause_t.loadFromFile("files/images/pause.png")) {
        std::cout << "Could not load pause texture!" << std::endl;
    }
    sf::Sprite pause_s;
    pause_s.setTexture(pause_t);
    pause_s.setPosition(sf::Vector2f( (colCount * 32 - 240), (32 * (rowCount + 0.5)) ));


    sf::Texture play_t;
    if (!play_t.loadFromFile("files/images/play.png")) {
        std::cout << "Could not load play texture!" << std::endl;
    }
    sf::Sprite play_s;
    play_s.setTexture(play_t);
    play_s.setPosition(sf::Vector2f( (colCount * 32 - 240), (32 * (rowCount + 0.5)) ));


    sf::Texture leaderboard_t;
    if (!leaderboard_t.loadFromFile("files/images/leaderboard.png")) {
        std::cout << "Could not load leaderboard texture!" << std::endl;
    }
    sf::Sprite leaderboard_s;
    leaderboard_s.setTexture(leaderboard_t);
    leaderboard_s.setPosition(sf::Vector2f( (colCount * 32 - 176), (32 * (rowCount + 0.5)) ));

    int flagCount = 0;
    bool debug = false;
    bool paused = false;
    bool wasPaused = false;
    bool showLeaderboard = false;
    int paused_time = 0;
    auto pause_start = std::chrono::system_clock::now();

    int seconds = 0;
    int minutes = 0;

    while (gameWindow.isOpen()) {
        sf::Event event;
        while (gameWindow.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                gameWindow.close();

            if (!showLeaderboard && event.type == sf::Event::MouseButtonPressed) {
                int mouseX = event.mouseButton.x;
                int mouseY = event.mouseButton.y;
                sf::Vector2f clickPos(mouseX, mouseY);
                int col = mouseX / 32;
                int row = mouseY / 32;

                if (leaderboard_s.getGlobalBounds().contains(clickPos)) {
                    showLeaderboard = true;
                    paused = true;
                    continue;
                }

                if (face_happy_s.getGlobalBounds().contains(clickPos)) {
                    board.reset(mineCount);
                    gameOver = false;
                    gameWon = false;
                    paused = false;
                    wasPaused = false;
                    paused_time = 0;
                    flagCount = 0;
                    seconds = 0;
                    minutes = 0;
                    start_time = std::chrono::system_clock::now();
                    continue;
                }

                // Pause
                if (pause_s.getGlobalBounds().contains(clickPos) && !gameOver && !gameWon) {
                    paused = !paused;
                    continue;
                }

                // Debug toggle
                if (debug_s.getGlobalBounds().contains(clickPos) && !gameOver && !gameWon) {
                    debug = !debug;
                    continue;
                }

                if (paused || gameOver || gameWon)
                    continue;

                if (row < rowCount && col < colCount) {
                    Tile* clickedTile = board.getTile(row, col);
                    if (!clickedTile) continue;

                    if (event.mouseButton.button == sf::Mouse::Left) {
                        if (!clickedTile->isFlagged() && !clickedTile->isRevealed()) {

                            clickedTile->reveal();
                            if (clickedTile->isMine()) {
                                gameOver = true;

                                // Reveal all mines
                                for (int i = 0; i < board.getRowCount(); ++i) {
                                    for (int j = 0; j < board.getColCount(); ++j) {
                                        Tile* t = board.getTile(i, j);
                                        if (t->isMine()) t->reveal();
                                    }
                                }

                            } else if (clickedTile->getAdjacentMines() == 0) {
                                revealAdjacent(board, row, col);
                            }
                        }
                    } else if (event.mouseButton.button == sf::Mouse::Right) {
                        if (!clickedTile->isRevealed()) {
                            clickedTile->toggleFlag();
                            if (clickedTile->isFlagged()) flagCount++;
                            else flagCount--;
                        }
                    }

                    gameWon = checkWin(board);

                    // flag all mines
                    if (gameWon) {
                        for (int i = 0; i < board.getRowCount(); ++i) {
                            for (int j = 0; j < board.getColCount(); ++j) {
                                Tile* t = board.getTile(i, j);
                                if (t->isMine() && !t->isFlagged())
                                    t->toggleFlag();
                            }
                        }
                        
                        auto now = std::chrono::system_clock::now();
                        int finalTime = std::chrono::duration_cast<std::chrono::seconds>(now - start_time).count() - paused_time;
                        
                        std::vector<std::string> oldLeaderboard = readLeaderboard();
                        std::vector<std::string> newLeaderboard = updateLeaderboard(finalTime, playerName);
                        showLeaderboardWindow(font, width, height);

                    }
                    
                }
            }
        }

        // timer updates
        if (paused && !wasPaused) {
            pause_start = std::chrono::system_clock::now();
            wasPaused = true;
        } else if (!paused && wasPaused) {
            paused_time += std::chrono::duration_cast<std::chrono::seconds>(std::chrono::system_clock::now() - pause_start).count();
            wasPaused = false;
        }

        if (!paused && !gameOver && !gameWon) {
            auto now = std::chrono::system_clock::now();
            int total_seconds = std::chrono::duration_cast<std::chrono::seconds>(now - start_time).count() - paused_time;
            minutes = total_seconds / 60;
            seconds = total_seconds % 60;
        }
        gameWindow.clear(sf::Color::White);

        if (showLeaderboard) {
            showLeaderboardWindow(font, width, height);
            showLeaderboard = false;
            paused = false;  
        }

        // render tiles
        if (!paused) {
            for (int row = 0; row < board.getRowCount(); ++row) {
                for (int col = 0; col < board.getColCount(); ++col) {
                    Tile* tile = board.getTile(row, col);
                    sf::Vector2f pos(col * 32, row * 32);
                    sf::Sprite sprite;
    
                    if (tile->isRevealed()) {
                        sprite.setTexture(tile_r_t);
                        sprite.setPosition(pos);
                        gameWindow.draw(sprite);
                        if (tile->isMine()) {
                            mine_s.setPosition(pos);
                            gameWindow.draw(mine_s);
                        } else if (tile->getAdjacentMines() > 0) {
                            numbers_s[tile->getAdjacentMines() - 1].setPosition(pos);
                            gameWindow.draw(numbers_s[tile->getAdjacentMines() - 1]);
                        }
                    } else {
                        sprite.setTexture(tile_h_t);
                        sprite.setPosition(pos);
                        gameWindow.draw(sprite);
                        if (tile->isFlagged()) {
                            flag_s.setPosition(pos);
                            gameWindow.draw(flag_s);
                        } else if (debug && tile->isMine()) {
                            mine_s.setPosition(pos);
                            gameWindow.draw(mine_s);
                        }
                    }
                }
            }
        } else {
            // draw all tiles as revealed
            for (int row = 0; row < board.getRowCount(); row++) {
                for (int col = 0; col < board.getColCount(); col++) {
                    sf::Sprite revealed;
                    revealed.setTexture(tile_r_t);
                    revealed.setPosition(sf::Vector2f(col * 32, row * 32));
                    gameWindow.draw(revealed);
                }
            }
        }

        // Timer digits
        digits_1s_s.setPosition(sf::Vector2f((colCount * 32 - 54 + 21), (32 * (rowCount + 0.5) + 16)));
        digits_1s_s.setTextureRect(sf::IntRect(((seconds % 10) * 21), 0, 21, 32));
        digits_2s_s.setPosition(sf::Vector2f((colCount * 32 - 54 - 21 + 21), (32 * (rowCount + 0.5) + 16)));
        digits_2s_s.setTextureRect(sf::IntRect(((seconds / 10 % 10) * 21), 0, 21, 32));
        digits_1m_s.setPosition(sf::Vector2f((colCount * 32 - 97), (32 * (rowCount + 0.5) + 16)));
        digits_1m_s.setTextureRect(sf::IntRect(((minutes / 10) * 21), 0, 21, 32));
        digits_2m_s.setPosition(sf::Vector2f((colCount * 32 - 97 + 21), (32 * (rowCount + 0.5) + 16)));
        digits_2m_s.setTextureRect(sf::IntRect(((minutes % 10) * 21), 0, 21, 32));
        gameWindow.draw(digits_1s_s);
        gameWindow.draw(digits_2s_s);
        gameWindow.draw(digits_1m_s);
        gameWindow.draw(digits_2m_s);

        // Mine counter
        int remaining = mineCount - flagCount;
        bool isNegative = remaining < 0;
        remaining = std::abs(remaining);
        int hundreds = (remaining / 100) % 10;
        int tens = (remaining / 10) % 10;
        int ones = remaining % 10;
        mine_digit1_s.setTextureRect(sf::IntRect(hundreds * 21, 0, 21, 32));
        mine_digit2_s.setTextureRect(sf::IntRect(tens * 21, 0, 21, 32));
        mine_digit3_s.setTextureRect(sf::IntRect(ones * 21, 0, 21, 32));
        mine_digit1_s.setPosition(33, 32 * (rowCount + 0.5) + 16);
        mine_digit2_s.setPosition(54, 32 * (rowCount + 0.5) + 16);
        mine_digit3_s.setPosition(75, 32 * (rowCount + 0.5) + 16);
        if (isNegative) {
            mine_digitn_s.setTextureRect(sf::IntRect(10 * 21, 0, 21, 32));
            mine_digitn_s.setPosition(12, 32 * (rowCount + 0.5) + 16);
            gameWindow.draw(mine_digitn_s);
        }
        gameWindow.draw(mine_digit1_s);
        gameWindow.draw(mine_digit2_s);
        gameWindow.draw(mine_digit3_s);

        // Face based on state
        if (gameOver)
            gameWindow.draw(face_lose_s);
        else if (gameWon)
            gameWindow.draw(face_win_s);
        else
            gameWindow.draw(face_happy_s);

        gameWindow.draw(debug_s);
        if (paused)
            gameWindow.draw(play_s);
        else
            gameWindow.draw(pause_s);
        gameWindow.draw(leaderboard_s);
        gameWindow.display();
    }
}