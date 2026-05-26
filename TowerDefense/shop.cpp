#include "shop.h"

Shop::Shop() {
    pMoney = 0;
    nTowers.resize(4); // Total of 4 tower types
    shopTowers.resize(4);

    nTowers[0] = 2; // Number of normal towers
    nTowers[1] = 1; // Number of explosive bullet towers
    nTowers[2] = 1; // Number of fire towers
    nTowers[3] = 1; // Number of slow towers

    shopTowers[0] = { 50, 100, 1, {0, 0}, BNORMAL, NORTH }; // radius, cost, fire rate, position, bullet type, direction
    shopTowers[1] = { 50, 300, 1, {0, 0}, BEXPLOSIVE, NORTH };
    shopTowers[2] = { 50, 200, 1, {0, 0}, BFIRE, NORTH };
    shopTowers[3] = { 50, 150, 1, {0, 0}, BSLOW, NORTH };
}

void Shop::showShop(vector<Tower>& tower_list) {
    int c = 0, ex = 0, mode = 0;
    int highlight = 0;
    bool exitShop = false;

    vector<vector<int>> savedShop;
    drawShop(savedShop);

    while (!exitShop) {
        drawCursor(highlight, mode);

        if (mode == 1) {
            if (highlight == 0) {
                UI::drawBG("./data/Button/i_2.png", 340 - 18, 143);
                UI::drawBG("./data/Button/play_1.png", 362 - 4, 143);
            }
            else {
                UI::drawBG("./data/Button/i_1.png", 340 - 18, 143);
                UI::drawBG("./data/Button/play_2.png", 362 - 4, 143);
            }
        }
        else {
            UI::drawBG("./data/Button/i_1.png", 340 - 18, 143);
            UI::drawBG("./data/Button/play_1.png", 362 - 4, 143);
        }

        Console::printScreen();

        // Movement
        c = _getch();
        if (c != 0 && c != 224) {
            if (c == KEY_ENTER) {
                if (mode == 1) {
                    // Print out tower type
                    if (highlight == 0) {
                        vector<vector<int>> savedInfo;
                        showInfo(savedInfo);
                        while (1) {
                            c = _getch();
                            if (c == KEY_ENTER) {
                                UI::closePopup(60, 15, savedInfo);
                                break;
                            }
                        }
                    }
                    // Continue to play
                    else
                        exitShop = true;
                }
                // Buy tower
                else {
                    Sound::playSoundEnter();
                    buyTower(tower_list, highlight);
                    Sound::playSoundCoin();
                    Sleep(150);
                }
            }
        }
        else {
            switch (ex = _getch())
            {
            case KEY_LEFT:
                Sound::playSoundMoveButton();
                highlight--;
                break;
            case KEY_RIGHT:
                Sound::playSoundMoveButton();
                highlight++;
                break;
            case KEY_UP:
                mode = 0;
                break;
            case KEY_DOWN:
                mode = 1;
                break;
            default:
                break;
            }
        }

        // Check highlight out of range
        if (mode == 0) {
            if (highlight < 0)
                highlight = 3;
            else if (highlight > 3)
                highlight = 0;
        }
        else {
            if (highlight < 0)
                highlight = 0;
            else if (highlight > 1)
                highlight = 1;
        }
    }
    UI::closePopup(60, 15, savedShop); // Close the shop
}

void Shop::updateShop() {
    for (int i = 0; i < nTowers.size(); i++)
        if (nTowers[i] < 3)
            nTowers[i]++;
}

void Shop::buyTower(vector<Tower>& tower_list, int i) {
    Tower bought_tower = shopTowers[i];
    if (pMoney >= bought_tower.getCost() && nTowers[i] > 0) {
        Sound::playSoundCoin();
        tower_list.push_back(bought_tower);
        pMoney -= bought_tower.getCost();
        nTowers[i]--;
    }
    else {
        Sound::playSoundError();
    }
}

void Shop::drawShop(vector<vector<int>>& savedShop) {
    Console::createSavedBuffer(savedShop, 60, 15, 350, 179); // Save current buffer before modifying it
    UI::popup("./data/Window/window.png", 60, 15, 350, 179); // Display popup with background
    UI::drawChar('S', 205, 40);
    UI::drawChar('H', 205 + 16, 40);
    UI::drawChar('O', 205 + 32, 40);
    UI::drawChar('P', 205 + 48, 40);
    UI::drawBG("./data/Gun/Basic gun/tower_arrow_east.png", 120, 68);
    UI::drawBG("./data/Gun/Exp gun/zeus_east.png", 120 + 65, 68);
    UI::drawBG("./data/Gun/Poison gun/gun.png", 120 + 120, 73);
    UI::drawBG("./data/Gun/Slow gun/gun_2.png", 120 + 180, 60);

    Console::printScreen(); // Print the screen to show changes
}

void Shop::showInfo(vector<vector<int>>& savedInfo) {
    Console::createSavedBuffer(savedInfo, 60, 15, 350, 179); // Save current buffer before modifying it
    UI::popup("./data/Window/window.png", 60, 15, 350, 179); // Display popup with background
    UI::drawBG("./data/Gun/Basic gun/tower_arrow_east.png", 100, 50);
    UI::drawBG("./data/Punctuation/2cham_1.png", 130, 72);
    UI::drawChar('B', 137 + 2, 72);
    UI::drawChar('A', 137 + 2 + 15, 72);
    UI::drawChar('S', 137 + 2 + 30, 72);
    UI::drawChar('I', 137 + 2 + 45, 72);
    UI::drawChar('C', 137 + 2 + 54, 72);

    UI::drawBG("./data/Gun/Exp gun/zeus_east.png", 100 + 160, 50);
    UI::drawBG("./data/Punctuation/2cham_1.png", 288, 72);
    UI::drawChar('E', 295 + 2, 72);
    UI::drawChar('X', 295 + 2 + 15, 72);
    UI::drawChar('P', 295 + 2 + 30, 72);
    UI::drawChar('L', 295 + 2 + 45, 72);
    UI::drawChar('O', 295 + 2 + 60, 72);
    UI::drawChar('S', 295 + 2 + 75, 72);

    UI::drawBG("./data/Gun/Poison gun/gun.png", 100 - 20, 100 + 10 + 5);
    UI::drawBG("./data/Punctuation/2cham_1.png", 130, 130);
    UI::drawChar('P', 137 + 2, 130);
    UI::drawChar('O', 137 + 2 + 15, 130);
    UI::drawChar('I', 137 + 2 + 30, 130);
    UI::drawChar('S', 137 + 2 - 6 + 45, 130);
    UI::drawChar('O', 137 + 2 - 6 + 60, 130);
    UI::drawChar('N', 137 + 2 - 6 + 75, 130);

    UI::drawBG("./data/Gun/Slow gun/gun_2.png", 100 + 160 - 20, 100 + 5);
    UI::drawBG("./data/Punctuation/2cham_1.png", 288, 130);
    UI::drawChar('S', 295 + 2, 130);
    UI::drawChar('L', 295 + 2 + 15, 130);
    UI::drawChar('O', 295 + 2 + 30, 130);
    UI::drawChar('W', 295 + 2 + 45, 130);
    Console::printScreen();
}

void Shop::drawCursor(int highlight, int mode) {
    UI::drawChar('1', 105 + 8, 118);
    UI::drawChar('0', 105 + 7 + 10, 118);
    UI::drawChar('0', 105 + 7 + 25, 118);

    UI::drawChar('3', 105 + 4 + 69, 118);
    UI::drawChar('0', 105 + 7 + 2 + 10 + 69, 118);
    UI::drawChar('0', 105 + 7 + 2 + 25 + 69, 118);

    UI::drawChar('2', 105 + 4 + 69 + 75, 118);
    UI::drawChar('0', 105 + 7 + 2 + 10 + 69 + 75, 118);
    UI::drawChar('0', 105 + 7 + 2 + 25 + 69 + 75, 118);


    UI::drawChar('1', 105 + 1 + 69 + 75 + 69, 118);
    UI::drawChar('5', 105 + 10 + 69 + 75 + 69, 118);
    UI::drawChar('0', 105 + 25 + 69 + 75 + 69, 118);
    if (mode == 0) {
        switch (highlight) {
        case 0:
            UI::drawChar('1', 105 + 8, 118, 2);
            UI::drawChar('0', 105 + 7 + 10, 118, 2);
            UI::drawChar('0', 105 + 7 + 25, 118, 2);
            break;
        case 1:
            UI::drawChar('3', 105 + 4 + 69, 118, 2);
            UI::drawChar('0', 105 + 7 + 2 + 10 + 69, 118, 2);
            UI::drawChar('0', 105 + 7 + 2 + 25 + 69, 118, 2);
            break;
        case 2:
            UI::drawChar('2', 105 + 4 + 69 + 75, 118, 2);
            UI::drawChar('0', 105 + 7 + 2 + 10 + 69 + 75, 118, 2);
            UI::drawChar('0', 105 + 7 + 2 + 25 + 69 + 75, 118, 2);
            break;
        case 3:
            UI::drawChar('1', 105 + 1 + 69 + 75 + 69, 118, 2);
            UI::drawChar('5', 105 + 10 + 69 + 75 + 69, 118, 2);
            UI::drawChar('0', 105 + 25 + 69 + 75 + 69, 118, 2);
            break;
        }
    }
}
