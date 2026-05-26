#include "utilities.h"

void Utils::playNewGame(const string& player_name) {
    Level lv;
    lv.pStats.setPlayerName(player_name);

    Map& map = lv.m;
    string map_name = chooseMap();
    map.setMapType(map_name);
    map.displayMap("./data/Map/" + map_name + "_map.png");

    lv.pStats.displayStatsBar(map_name);
    lv.pStats.displayLevel(lv.nthLevel);
    lv.pStats.displayScore();
    lv.pStats.displayMoney();
    lv.pStats.displayName();

    Console::createSavedBuffer(lv.tm.tower_buffers,
                               lv.mtopLeftX,
                               lv.mtopLeftY,
                               map.getWidth(), map.getHeight()); // For selling towers later

    Console::printScreen();

    lv.wave.createPath(map_name);
    int total_levels = 4;
    for (int i = 1; i <= total_levels; i++) {
        lv.isStopped = false;
        lv.startPreLvl();
        lv.startLvl();

        if (lv.isQuit || lv.isLost)
            break;

        if (i < total_levels) // Update after every level, except for the last
            lv.updateLvl();
    }
    // Check game state (win or lose)
    if (!lv.isQuit) {
        if (!lv.isLost) {
            Sound::playSoundWinGame();
            displayWin(lv.pStats.getName(), lv.pStats.getPlayerScore());
        }
        else {
            displayLose(lv.pStats.getName(), lv.pStats.getPlayerScore());
        }
    }

    lv.saveLeaderboard();
}

void Utils::loadGame(const string& fileName) {
    Level lv;
    lv.loadLvl(fileName);

    Map map = lv.m;
    string map_name = map.getMapType();
    vector<Tower> tlist = lv.tm.placed_towers;

    map.displayMap("./data/Map/" + map_name + "_map.png");
    lv.pStats.displayStatsBar(map_name);
    lv.pStats.displayLevel(lv.nthLevel);
    lv.pStats.displayScore();
    lv.pStats.displayMoney();
    lv.pStats.displayName();

    Console::createSavedBuffer(lv.tm.tower_buffers,
                               lv.mtopLeftX,
                               lv.mtopLeftY,
                               map.getWidth(), map.getHeight()); // For selling towers later

    for (int i = 0; i < tlist.size(); i++)
        tlist[i].drawTower();
    Console::printScreen();

    lv.wave.createPath(map_name);
    int total_levels = 4;
    for (int i = lv.nthLevel; i <= total_levels; i++) {
        lv.isStopped = false;
        if (i > lv.nthLevel)
            lv.startPreLvl();

        lv.startLvl();

        if (lv.isQuit || lv.isLost)
            break;

        if (i < total_levels) // Update after every level, except for the last
            lv.updateLvl();
    }

    // Check game state (win or lose)
    if (!lv.isQuit) {
        if (!lv.isLost) {
            Sound::playSoundWinGame();
            displayWin(lv.pStats.getName(), lv.pStats.getPlayerScore());
        }
        else {
            displayLose(lv.pStats.getName(), lv.pStats.getPlayerScore());
        }
    }

    lv.saveLeaderboard();
}

void Utils::displayLeaderBoardHeader(bool& isPlay) {
    string text = "LEADER BOARD"; // Title to display
    while (!isPlay) {
        for (int colorMode = 1; colorMode <= 3; ++colorMode) {
            if (isPlay)
                break;
            // Paths for each letter with the color mode
            string L = "./data/Alphabet_Header/L-" + to_string(colorMode) + ".png";
            string E = "./data/Alphabet_Header/E-" + to_string(colorMode) + ".png";
            string A = "./data/Alphabet_Header/A-" + to_string(colorMode) + ".png";
            string D = "./data/Alphabet_Header/D-" + to_string(colorMode) + ".png";
            string R = "./data/Alphabet_Header/R-" + to_string(colorMode) + ".png";
            string B = "./data/Alphabet_Header/B-" + to_string(colorMode) + ".png";
            string O = "./data/Alphabet_Header/O-" + to_string(colorMode) + ".png";

            // Draw "LEADER"
            int xStartLeader = 52; // Starting x-coordinate for "LEADER"
            UI::drawBG(L, xStartLeader, 0);
            UI::drawBG(E, xStartLeader + 33, 0);
            UI::drawBG(A, xStartLeader + 66, 0);
            UI::drawBG(D, xStartLeader + 99, 0);
            UI::drawBG(E, xStartLeader + 132, 0);
            UI::drawBG(R, xStartLeader + 165, 0);

            // Draw "BOARD" next to "LEADER"
            int xStartBoard = xStartLeader + 200; // Starting x-coordinate for "BOARD"
            UI::drawBG(B, xStartBoard, 0);
            UI::drawBG(O, xStartBoard + 33, 0);
            UI::drawBG(A, xStartBoard + 66, 0);
            UI::drawBG(R, xStartBoard + 99, 0);
            UI::drawBG(D, xStartBoard + 132, 0);

            Console::printScreenSlow();
            
            Sleep(1500); // Pause for animation
        }
    }
}

void Utils::showLeaderboard() {
    vector<string> names;
    vector<int> scores;

    fstream file("./records/Leaderboard.bin", ios::in | ios::binary);
    if (file) {
        string p_name;
        int p_name_len, p_score;

        while (true) {
            if (file.eof())
                break;

            file.read(reinterpret_cast<char*>(&p_name_len), sizeof(p_name_len));
            p_name.resize(p_name_len);
            file.read(&p_name[0], p_name_len);


            file.read(reinterpret_cast<char*>(&p_score), sizeof(p_score));

            names.push_back(p_name);
            scores.push_back(p_score);
        }

        file.close();
    }

    // Sort leaderboard
    for (int i = 0; i < scores.size(); i++)
        for (int j = i + 1; j < scores.size(); j++)
            if (scores[i] < scores[j]) {
                swap(scores[i], scores[j]);
                swap(names[i], names[j]);
            }

    // Print top 10 players
	Sound::playSoundLeaderboard();
    UI::drawBG("./data/Window/leaderboard.png", 0, 0);
    for (int i = 0; i < scores.size() && i < 10; i++) {
        UI::drawWord(names[i], 62, 15 + 19 * i + 30);
        string score = to_string(scores[i]);
        UI::drawWord(score, 230, 15 + 19 * i + 30);
    }
    Console::printScreen();

    bool isPlay = false;
    thread header(&Utils::displayLeaderBoardHeader, this, ref(isPlay));

    int choice;
    while (1) {
        choice = _getch();
        if (choice == KEY_ESCAPE) {
			Sound::stopSound("powershell");
            isPlay = true;
            break;
        }
    }
	Sound::playSoundMenu();
    header.join();
}

void Utils::adjustSound() {
    vector<vector<int>> savedSound;
    Console::createSavedBuffer(savedSound, 60, 15, 348, 177); // Save current buffer before modifying it
    UI::popup("./data/Window/window.png", 60, 15, 348, 177); // Display popup with background
    int choice;
    while (1) {
        drawIconSound();
        choice = _getch();
        if (choice == KEY_ENTER) {
            Sound::setButton();
            clearChar();
            drawIconSound();
            if (!Sound::getButton()) {
                Sound::stopSound("powershell");
            }
            else {
                Sound::playSoundMenu();
            }
        }
        if (choice == KEY_ESCAPE)
            break;
    }
    UI::closePopup(60, 15, savedSound);
}

bool Utils::showExit() {
    Console::goToXY(20, 10);
    cout << "Youre out";
    return true;
}

string Utils::chooseMap() {
    vector<string> map_types = { "leaf", "aqua", "fire" };
    int c = 0, ex = 0;
    int highlight = 0;
    vector<vector<int>> savedChoiceMap;

    Console::createSavedBuffer(savedChoiceMap, 60, 15, 348, 177); // Save current buffer before modifying it
    UI::popup("./data/Window/window.png", 60, 15, 348, 177); // Display popup with background
    UI::drawChar('M', 205, 40, 2);
    UI::drawChar('A', 205 + 19, 40, 2);
    UI::drawChar('P', 205 + 34, 40, 2);
    // add icon map
    UI::drawBG("./data/Theme Map/leaf_ball.png", 110, 83);
    UI::drawBG("./data/Theme Map/aqua_ball.png", 120 + 65, 83);
    UI::drawBG("./data/Theme Map/fire_ball.png", 120 + 145, 83);
    UI::drawBG("./data/Theme Map/random_ball.png", 120 + 218, 83);
    thread threadSound1(Sound::playSoundChooseMap);
    while (1) {
        // add map's name
        UI::drawChar('l', 85, 105);
        UI::drawChar('e', 85 + 16 - 1, 105);
        UI::drawChar('a', 85 + 32 - 2, 105);
        UI::drawChar('f', 85 + 48 - 3, 105);

        UI::drawChar('a', 85 + 10 + 65, 105);
        UI::drawChar('q', 85 + 10 + 81, 105);
        UI::drawChar('u', 85 + 10 + 97, 105);
        UI::drawChar('a', 85 + 10 + 113, 105);

        UI::drawChar('f', 85 + 10 + 150, 105);
        UI::drawChar('i', 85 + 10 + 165, 105);
        UI::drawChar('r', 85 + 10 + 174, 105);
        UI::drawChar('e', 85 + 10 + 189, 105);

        UI::drawChar('r', 85 + 10 + 225, 105);
        UI::drawChar('a', 85 + 10 + 240, 105);
        UI::drawChar('n', 85 + 10 + 255, 105);
        UI::drawChar('d', 85 + 10 + 270, 105);
        if (highlight == 0) {
            UI::drawChar('l', 85, 105, 2);
            UI::drawChar('e', 85 + 16 - 1, 105, 2);
            UI::drawChar('a', 85 + 32 - 2, 105, 2);
            UI::drawChar('f', 85 + 48 - 3, 105, 2);
        }
        else if (highlight == 1) {
            UI::drawChar('a', 85 + 10 + 65, 105, 2);
            UI::drawChar('q', 85 + 10 + 81, 105, 2);
            UI::drawChar('u', 85 + 10 + 97, 105, 2);
            UI::drawChar('a', 85 + 10 + 113, 105, 2);
        }
        else if (highlight == 2) {
            UI::drawChar('f', 85 + 10 + 150, 105, 2);
            UI::drawChar('i', 85 + 10 + 165, 105, 2);
            UI::drawChar('r', 85 + 10 + 174, 105, 2);
            UI::drawChar('e', 85 + 10 + 189, 105, 2);
        }
        else if (highlight == 3) {
            UI::drawChar('r', 85 + 10 + 225, 105, 2);
            UI::drawChar('a', 85 + 10 + 240, 105, 2);
            UI::drawChar('n', 85 + 10 + 255, 105, 2);
            UI::drawChar('d', 85 + 10 + 270, 105, 2);
        }

        Console::printScreen();
        // Movement
        c = _getch();
        if (c == 0 || c == 224) {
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
            default:
                break;
            }
        }
        else if (c == KEY_ENTER) {
            UI::closePopup(60, 15, savedChoiceMap);
            Sound::playSoundEnter();
            Sleep(250);
            if (highlight == 3)
                highlight = rand() % 3;
            Sound::stopSound("powershell");
            threadSound1.join();
            return map_types[highlight];
        }

        // Check highlight out of range
        if (highlight < 0)
            highlight = 3;
        else if (highlight > 3)
            highlight = 0;
    }
}

void Utils::drawIconSound() {
    if (Sound::getButton()) {
        UI::drawBG("./data/Button/sound_1.png", 160, 88);
        UI::drawChar('S', 210, 95);
        UI::drawChar('O', 226, 95);
        UI::drawChar('U', 242, 95);
        UI::drawChar('N', 258, 95);
        UI::drawChar('D', 276, 95);
    }
    else {
        UI::drawBG("./data/Button/not_sound_1.png", 160, 88);
        UI::drawChar('N', 210, 95);
        UI::drawChar('O', 227, 95);
        UI::drawChar('T', 243, 95);
        UI::drawChar('S', 275, 95);
        UI::drawChar('O', 291, 95);
        UI::drawChar('U', 307, 95);
        UI::drawChar('N', 323, 95);
        UI::drawChar('D', 341, 95);
    }
    Console::printScreen();
}

void Utils::clearChar() {
    UI::drawBG("./data/Window/Clear_Char.png", 210, 95);
    UI::drawBG("./data/Window/Clear_Char.png", 226, 95);
    UI::drawBG("./data/Window/Clear_Char.png", 242, 95);
    UI::drawBG("./data/Window/Clear_Char.png", 274, 95);
    UI::drawBG("./data/Window/Clear_Char.png", 290, 95);
    UI::drawBG("./data/Window/Clear_Char.png", 306, 95);
    UI::drawBG("./data/Window/Clear_Char.png", 322, 95);
    UI::drawBG("./data/Window/Clear_Char.png", 340, 95);
    Console::printScreen();
}

void Utils::displayWin(const string& Name, const int& Score) {
    vector<vector<int>> saved;
    Console::createSavedBuffer(saved, 60, 15, 348, 177); // Save current buffer before modifying it
    UI::popup("./data/Window/window.png", 60, 15, 348, 177); // Display popup with background
    string score = to_string(Score);
    UI::drawChar('C', 137, 40, 2);
    UI::drawChar('O', 137 + 15, 40, 2);
    UI::drawChar('N', 137 + 30, 40, 2);
    UI::drawChar('G', 137 + 47, 40, 2);
    UI::drawChar('R', 137 + 62, 40, 2);
    UI::drawChar('A', 137 + 77, 40, 2);
    UI::drawChar('T', 137 + 92, 40, 2);
    UI::drawChar('U', 137 + 109, 40, 2);
    UI::drawChar('L', 137 + 124, 40, 2);
    UI::drawChar('A', 137 + 139, 40, 2);
    UI::drawChar('T', 137 + 154, 40, 2);
    UI::drawChar('I', 137 + 171, 40, 2);
    UI::drawChar('O', 137 + 180, 40, 2);
    UI::drawChar('N', 137 + 195, 40, 2);

    UI::drawChar('N', 90, 83);
    UI::drawChar('A', 90 + 17, 83);
    UI::drawChar('M', 90 + 32, 83);
    UI::drawChar('E', 90 + 51, 83);
    UI::drawBG("./data/Punctuation/2cham_1.png", 158, 83);
    for (int i = 0; i < Name.size(); i++) {
        UI::drawChar(Name[i], 167 + 17 * i, 83);
    }
    UI::drawChar('S', 90, 125);
    UI::drawChar('C', 90 + 15, 125);
    UI::drawChar('O', 90 + 30, 125);
    UI::drawChar('R', 90 + 45, 125);
    UI::drawChar('E', 90 + 60, 125);
    UI::drawBG("./data/Punctuation/2cham_1.png", 167, 125);
    for (int i = 0; i < score.size(); ++i) {
        UI::drawChar(score[i], 177 + 17 * i, 125);
    }
    Console::printScreen();
    Sleep(8000);
    UI::closePopup(60, 15, saved);
}

void Utils::displayLose(const string& Name, const int& Score) {
    vector<vector<int>> saved;
    Console::createSavedBuffer(saved, 60, 15, 348, 177); // Save current buffer before modifying it
    UI::popup("./data/Window/window.png", 60, 15, 348, 177); // Display popup with background
    string score = to_string(Score);
    UI::drawChar('L', 207, 40);
    UI::drawChar('O', 207 + 15, 40);
    UI::drawChar('S', 207 + 30, 40);
    UI::drawChar('E', 207 + 45, 40);

    UI::drawChar('N', 90, 83);
    UI::drawChar('A', 90 + 17, 83);
    UI::drawChar('M', 90 + 32, 83);
    UI::drawChar('E', 90 + 51, 83);
    UI::drawBG("./data/Punctuation/2cham_1.png", 158, 83);
    for (int i = 0; i < Name.size(); i++) {
        UI::drawChar(Name[i], 167 + 17 * i, 83);
    }
    UI::drawChar('S', 90, 125);
    UI::drawChar('C', 90 + 15, 125);
    UI::drawChar('O', 90 + 30, 125);
    UI::drawChar('R', 90 + 45, 125);
    UI::drawChar('E', 90 + 60, 125);
    UI::drawBG("./data/Punctuation/2cham_1.png", 167, 125);
    for (int i = 0; i < score.size(); ++i) {
        UI::drawChar(score[i], 177 + 17 * i, 125);
    }
    UI::drawBG("./data/Enemy/Leaf/Chopper/Chopper_1.png", 320, 155);
    UI::drawBG("./data/Enemy/Fire/Knight/knight_1.png", 341, 155);
    UI::drawBG("./data/Enemy/Aqua/Monster red eyes/monster_red_eye_1.png", 362, 155);
    Console::printScreen();
    Sleep(8000);
    UI::closePopup(60, 15, saved);
}