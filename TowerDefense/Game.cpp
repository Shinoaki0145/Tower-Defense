#include "game.h"

Utils utils;
Game* Game::instance = nullptr;

Game::Game() {
    isPlayed = isExit = false;
}

Game* Game::getInstance() {
    if (instance == nullptr)
        instance = new Game;

    return instance;
}

void Game::removeInstance() {
    if (instance) {
        delete instance;
        instance = nullptr;
    }
}

void Game::startGame() {
    Console::setUpWindow();
    Console::initBuffers();

    DWORD volume = 0x7FFF7FFF;
    waveOutSetVolume(0, volume);

	Sound::playSoundMenu();

    int highlight = 0;
    int nums_highlight = 5;
    int choice, ex;

    UI::drawBG("./data/Window/background_menu.png", 0, 0);
    Console::printScreen();

    thread menu_animation1(&Game::displayEnemy, this);
    thread menu_animation2(&Game::displayTitle, this);

    while (true) {
        displayMenu(highlight);

        choice = _getch();
        if (choice == 0 || choice == 224) {
            switch (ex = _getch()) {
            case KEY_UP:
            case KEY_LEFT: {
                Sound::playSoundMoveButton();
                if (highlight == 0)
                    highlight = nums_highlight - 1;
                else
                    highlight--;
                break;
            }
            case KEY_DOWN:
            case KEY_RIGHT: {
                Sound::playSoundMoveButton();
                if (highlight == nums_highlight - 1)
                    highlight = 0;
                else
                    highlight++;
                break;
            }
            default:
                break;
            }
        }
        else if (choice == KEY_ENTER) {
            Sound::playSoundEnter();
            isPlayed = true;
            if (highlight != 3)
                Sound::stopSound("powershell");
            vector<vector<int>> saved;
            if (highlight == 0) {
                string player_name = selectName(saved, highlight);
                if (player_name.empty())
                    UI::closePopup(60, 15, saved);
                else {
                    if (checkExistedName(player_name) == false) {
                        UI::drawBG("./data/Button/play_2.png", 353, 140 - 8);
                        Console::printScreen();
                        UI::closePopup(60, 15, saved);
                        utils.playNewGame(player_name);
                    }
                }
            }
            else if (highlight == 1) {
                string player_name = selectName(saved, highlight);
                if (player_name.empty())
                    UI::closePopup(60, 15, saved);
                else {
                    if (checkExistedName(player_name) == true) {
                        if (askToPlayFromStart()) {
                            utils.playNewGame(player_name);
                        }
                        else
                            utils.loadGame("./records/" + player_name + ".bin");
                    }
                }
            }
            else if (highlight == 2)
                utils.showLeaderboard();
            else if (highlight == 3) {
                utils.adjustSound();
            }
            else {
                if (utils.showExit()) {
                    isPlayed = false; // stop menu animation
                    isExit = true; // stop menu animation
                    break;
                }
            }
            UI::drawBG("./data/Window/background_menu.png", 0, 0);
            Console::printScreen();
            isPlayed = false;
        }
        Sleep(150);
    }

    Sound::stopSound("powershell");
    menu_animation1.join();
    menu_animation2.join();
}

void Game::displayMenu(int highlight) {
    string button_path = "./data/Button/";
    string choices[] = { "play", "load", "leaderboard", "setting", "exit" };
    const int numChoices = sizeof(choices) / sizeof(choices[0]);

    for (int i = 0; i < numChoices; ++i) {
        int mode = 1;
        if (i == highlight)
            mode = 2;

        string button_link = button_path + choices[i] + '_' + to_string(mode) + ".png";
        UI::drawBG(button_link, i + i * 70 + 60, 170);
    }
    Console::printScreen();
}

bool Game::checkExistedName(const string& name) {
    string path = "./records/" + name + ".bin";
    ifstream inFile(path.c_str(), ios::binary);

    if (!inFile)
        return false;

    inFile.close();
    return true;
}

string Game::selectName(vector<vector<int>>& saved, int highlight) {
    string result;
    int max_len = 10;
    int startX = 170, startY = 83;

    Console::createSavedBuffer(saved, 60, 15, 348, 177); // Save current buffer before modifying it
    UI::popup("./data/Window/window.png", 60, 15, 348, 177); // Display popup with background
    UI::drawChar('W', 177, 40, 2);
    UI::drawChar('E', 177 + 4 + 15, 40, 2);
    UI::drawChar('L', 177 + 4 + 30, 40, 2);
    UI::drawChar('C', 177 + 4 + 45, 40, 2);
    UI::drawChar('O', 177 + 4 + 60, 40, 2);
    UI::drawChar('M', 177 + 4 + 75, 40, 2);
    UI::drawChar('E', 177 + 4 + 4 + 90, 40, 2);

    UI::drawChar('N', 90, 83);
    UI::drawChar('A', 90 + 17, 83);
    UI::drawChar('M', 90 + 32, 83);
    UI::drawChar('E', 90 + 51, 83);
    UI::drawBG("./data/Punctuation/2cham_1.png", 159, 83);
    UI::drawBG("./data/Button/play_1.png", 353, 140 - 8);
	UI::drawBG("./data/Button/tick_1.png", 353, 71 + 4);
	if (highlight == 1)
		UI::drawBG("./data/Button/load_1.png", 316, 140 - 8);

    Console::printScreen();

    vector<vector<int>> name_buffer;
    Console::createSavedBuffer(name_buffer, startX, startY, startX + 16 * max_len, startY + 16);
    int c;
    while (true) {
        c = _getch();
        if (c != 0 && c != 224) {
            if (isalnum(c)) {
                int len = result.size();
                if (len < max_len) {
                    UI::drawChar(c, startX + len * 15, startY);
                    result.push_back(c);
                }
            }
            else if (c == KEY_BACKSPACE) {
                if (!result.empty()) {
                    Console::writeFromSavedBuffer(name_buffer, startX, startY);
                    result.pop_back();
                    int len = result.size();
                    for (int i = 0; i < len; i++)
                        UI::drawChar(result[i], startX + i * 15, startY);
                }
            }
            else if (c == KEY_ENTER) {
                if (!result.empty()) {
                    UI::drawBG("./data/Button/tick_2.png", 353, 71 + 4);
                    Console::printScreen();

                    c = _getch();
                    if (c == KEY_ENTER)
                        break;

                    UI::drawBG("./data/Button/tick_1.png", 353, 71 + 4);
                    Console::printScreen();
                }
            }
            else if (c == KEY_ESCAPE)
                return "";
        }
        else
            c = _getch();

        Console::printScreen();
    }

    for (int i = 0; i < result.size(); i++)
       result[i] = tolower(result[i]);

    return result;
}

bool Game::askToPlayFromStart() {
    int highlight = 0;
    int nums_highlight = 2;
    int choice, ex;

    while (true) {
		// Print when choosing new game or load from old save
        string button_path = "./data/Button/";
        string choices[] = { "play", "load"};
        const int numChoices = sizeof(choices) / sizeof(choices[0]);

        for (int i = 0; i < numChoices; ++i) {
            int mode = 1;
            if (i == highlight)
                mode = 2;

            string button_link = button_path + choices[i] + '_' + to_string(mode) + ".png";
			if (i == 0)
				UI::drawBG(button_link, 353, 140 - 8);
			else
                UI::drawBG(button_link, 316, 140 - 8);
        }
        Console::printScreen();

		// Choose new game or load from saved
        choice = _getch();
        if (choice == 0 || choice == 224) {
            switch (ex = _getch()) {
            case KEY_UP:
            case KEY_LEFT: {
                Sound::playSoundMoveButton();
                if (highlight == 0)
                    highlight = nums_highlight - 1;
                else
                    highlight--;
                break;
            }
            case KEY_DOWN:
            case KEY_RIGHT: {
                Sound::playSoundMoveButton();
                if (highlight == nums_highlight - 1)
                    highlight = 0;
                else
                    highlight++;
                break;
            }
            default:
                break;
            }
        }
        else if (choice == KEY_ENTER) {
            if (highlight == 0) {
				return true;
			}
			else{
				return false;
            }
        }
        Sleep(150);
    }
    return false;
}

void Game::displayEnemy() {
    int mode = 1;

    vector<vector<int>> saved1, saved2;
    Console::createSavedBuffer(saved1, 10, 80, 16, 16);
    Console::createSavedBuffer(saved2, 42, 80, 16, 16);

    while (!isExit) {
        while (isPlayed) {
            Sleep(1000);
        }

        UI::drawBG("./data/Enemy/Aqua/Bat/bat_" + to_string(mode) + ".png", 10, 80);
        UI::drawBG("./data/Enemy/Aqua/Dog/dog_" + to_string(mode) + ".png", 42, 80);

        UI::drawBG("./data/Enemy/Fire/Death/death_" + to_string(mode) + ".png", 400, 220);
        UI::drawBG("./data/Enemy/Fire/Demon/demon_" + to_string(mode) + ".png", 356, 220);
        UI::drawBG("./data/Enemy/Fire/Mage/mage_" + to_string(mode) + ".png", 292, 220);
        UI::drawBG("./data/Enemy/Fire/Witch/witch_" + to_string(mode) + ".png", 228, 220);

        UI::drawBG("./data/Enemy/Leaf/Chopper/chopper_" + to_string(mode) + ".png", 26, 100);
        UI::drawBG("./data/Enemy/Leaf/Franky/franky_" + to_string(mode) + ".png", 50, 220);
        UI::drawBG("./data/Enemy/Leaf/Luffy/luffy_" + to_string(mode) + ".png", 114, 220);
        UI::drawBG("./data/Enemy/Leaf/Sanji/sanji_" + to_string(mode) + ".png", 178, 220);
        UI::drawBG("./data/Enemy/Leaf/Usopp/usopp_" + to_string(mode) + ".png", 350, 100);
        UI::drawBG("./data/Enemy/Leaf/Zoro/zoro_" + to_string(mode) + ".png", 296, 100);

        mode++;

        if (mode > 3)
            mode = 1;

        Console::printScreen();
        
        Sleep(500);

        if (mode < 3) {
            Console::writeFromSavedBuffer(saved1, 10, 80);
            Console::writeFromSavedBuffer(saved2, 42, 80);
        }
    }
}

void Game::displayTitle() {
    string text = "TOWER DEFENSE"; // Title to display
    while (!isExit) {
        while (isPlayed) {
            Sleep(1000);
        }

        for (int colorMode = 1; colorMode <= 3; ++colorMode) {
            if (isExit)
                break;
		    if(isPlayed)
			    continue;
            string T = "./data/Alphabet_Header/T-" + to_string(colorMode) + ".png";
            string O = "./data/Alphabet_Header/O-" + to_string(colorMode) + ".png";
            string W = "./data/Alphabet_Header/W-" + to_string(colorMode) + ".png";
            string E = "./data/Alphabet_Header/E-" + to_string(colorMode) + ".png";
            string R = "./data/Alphabet_Header/R-" + to_string(colorMode) + ".png";

            string D = "./data/Alphabet_Header/D-" + to_string(colorMode) + ".png";
            string F = "./data/Alphabet_Header/F-" + to_string(colorMode) + ".png";
            string N = "./data/Alphabet_Header/N-" + to_string(colorMode) + ".png";
            string S = "./data/Alphabet_Header/S-" + to_string(colorMode) + ".png";

            UI::drawBG(T, 35, 40);
            UI::drawBG(O, 35 + 33, 40);
            UI::drawBG(W, 35 + 66, 40);
            UI::drawBG(E, 35 + 99, 40);
            UI::drawBG(R, 35 + 132, 40);

            UI::drawBG(D, 35 + 132 + 15 + 33, 40);
            UI::drawBG(E, 35 + 132 + 15 + 66, 40);
            UI::drawBG(F, 35 + 132 + 15 + 99, 40);
            UI::drawBG(E, 35 + 132 + 15 + 132, 40);
            UI::drawBG(N, 35 + 132 + 15 + 165, 40);
            UI::drawBG(S, 35 + 132 + 15 + 198, 40);
            UI::drawBG(E, 35 + 132 + 15 + 231, 40);
            Console::printScreenSlow();
            
            Sleep(1500);
        }
    }
}