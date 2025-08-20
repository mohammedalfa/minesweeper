#include <iostream>
#include <SFML/Graphics.hpp>
#include "welcomeWindow.h"
#include "gameWindow.h"

using namespace std;

int main() {


    int rowCount;
    int colCount;
    int mineCount;

    ifstream config("files/config.cfg");
    if (config.is_open()) {
        config >> colCount;
        config >> rowCount;
        config >> mineCount;
        config.close();
    } else {
        cout << "Could not open config.cfg" << endl;
        return 1;
    }

    int width = (colCount * 32);
    int height = (rowCount * 32) + 100; 

    string playerName = "";

    doWelcomeStuff(playerName, width, height);

    if (playerName != "") {
        doGameStuff(mineCount, width, height, rowCount, colCount, playerName);
    }

    return 0;
}