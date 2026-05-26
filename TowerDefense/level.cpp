#include "level.h"

Level::Level() {
    mtopLeftX = m.getTopLeftCorner().getX();
    mtopLeftY = m.getTopLeftCorner().getY();
    
    nthLevel = nthWave = 1;
    nWaves = 1;
    
    isStopped = isPaused = isLost = isQuit = false;
}

void Level::saveToMapBuffer() {
    Console::createSavedBuffer(map_buffer, mtopLeftX, mtopLeftY, m.getWidth(), m.getHeight());
}

void Level::drawFromMapBuffer() {
    Console::writeFromSavedBuffer(map_buffer, mtopLeftX, mtopLeftY);
    Console::printScreen();
}

void Level::startPreLvl() {
    shop.pMoney = pStats.getPlayerMoney();

    if (nthLevel > 1) {
        int income = tm.sellTower();
        pStats.setPlayerMoney(pStats.getPlayerMoney() + income);
    }
        
    saveToMapBuffer();
    shop.showShop(tm.unplaced_towers);

    int towerX = mtopLeftX + 1, towerY = mtopLeftY + 20;
    int c = 0, ex = 0;
    Point towerPos;
    vector<vector<int>> saved;

    while (!isStopped) {
        towerPos = { towerX, towerY };
        Console::createSavedBuffer(saved, towerX, towerY, 16, 16);
        UI::drawBG("./data/Alphabet/T_2.png", towerX, towerY);
        Console::printScreenSlow();
        c = _getch();
        if (c == 0 || c == 224) {
            switch (ex = _getch())
            {
            case KEY_LEFT:
                towerX--;
                break;
            case KEY_RIGHT:
                towerX++;
                break;
            case KEY_UP:
                towerY--;
                break;
            case KEY_DOWN:
                towerY++;
            default:
                break;
            }
        }
        else if (c == KEY_ENTER) {
            Sound::playSoundEnter();
            bool placeable = true;
            vector<vector<Point>> list = wave.getPathList();
            for (int i = 0; i < list.size(); i++) {
                if (!tm.checkPlacing(towerPos, list[i])) {
                    placeable = false;
                    break;
                }
            }

            if (placeable)
            {
                Console::writeFromSavedBuffer(map_buffer, mtopLeftX, mtopLeftY);
                tm.placeTower(towerPos);
                tm.adjustDirection(towerPos);
                saveToMapBuffer();
            }
            else
                Sound::playSoundError();
        }
        else if (c == 's')
            shop.showShop(tm.unplaced_towers);
        else if (c == 'p') {
            if (!tm.placed_towers.empty()) {
                Console::writeFromSavedBuffer(map_buffer, mtopLeftX, mtopLeftY);
                Console::printScreen();
                break;
            }
            else
                Sound::playSoundError();
        }
        else if (c == KEY_ESCAPE)
            pauseLvl();

        if (towerX == mtopLeftX)
            towerX++;
        else if (towerX + 64 == mtopLeftX + m.getWidth())
            towerX--;

        if (towerY == mtopLeftY)
            towerY++;
        else if (towerY + 64 == mtopLeftY + m.getHeight())
            towerY--;

        Console::writeFromSavedBuffer(saved, towerPos.getX(), towerPos.getY());
    }

    // After done buying towers, calculate player's money
    pStats.setPlayerMoney(shop.pMoney);
    pStats.displayMoney();
}

void Level::startLvl() {
    saveToMapBuffer();
    thread pause_thread(&Level::listenToKeys, this);
    thread draw_thread(&Level::drawLvl, this);

    int total_types = wave.getNoTypes();
    vector<int> er = wave.getRate();
    vector<Enemy> enemies;

    vector<thread> towerThread;
    vector<thread> enemyThread;

    // Get towers ready
    for (int i = 0; i < tm.placed_towers.size(); i++) {
        Tower& t = tm.placed_towers[i];
        towerThread.push_back(thread(&Level::activateTower, this, ref(t), ref(enemies)));
        Sleep(500);
    }

    // Prepare the wave if load from file
    for (int i = 1; i < nthWave; i++)
        wave.updateWave();

    // Start the wave
    for (int w = nthWave; w <= nWaves; w++) {
        for (int type = 0; type < total_types; type++) {
            int nEnemies = er[type];
            for (int i = 0; i < nEnemies; i++)
                enemies.push_back(wave.spawnEnemy(type));
        }

        for (int i = 0; i < enemies.size(); i++) {
            enemyThread.push_back(thread(&Level::moveEnemy, this, ref(enemies[i])));
            if (enemies[i].getType() == ENORMAL || enemies[i].getType() == EGOBLIN) {
                //Sound::playSoundEnemy();
            }
            else if (enemies[i].getType() == EBOSS) {
                //Sound::playSoundBoss();
            }
            Sleep(2000);
        }

        for (int i = 0; i < enemyThread.size(); i++)
            enemyThread[i].join();
        
        enemies.clear();
        enemyThread.clear();

        if (isStopped)
            break;

        // Increase number of enemies of each type
        wave.updateWave();
    }

    isStopped = true;
    Console::printScreen();

    for (int i = 0; i < towerThread.size(); i++)
        towerThread[i].join();
    pause_thread.join();
    draw_thread.join();
}

void Level::updateLvl() {
    shop.updateShop();
    wave.upgradeWave();
    nthLevel++;
    nthWave = 1;
}

void Level::pauseLvl() {
    Console::printScreen();
    int highlight = 0;
    int c, ex;
    vector<vector<int>> saved;
    Console::createSavedBuffer(saved, 60, 15, 348, 177);
    UI::popup("./data/Window/window.png", 60, 15, 348, 177); // Display popup with background

    while (1) {
        drawWindowPause(highlight);

        c = _getch();
        if(c == 0 || c == 224) {
            switch (ex = _getch())
            {
            case KEY_UP:
                Sound::playSoundMoveButton();
                highlight--;
                break;
            case KEY_DOWN:
                Sound::playSoundMoveButton();
                highlight++;
                break;
            default:
                break;
            }
        }
        else if (c == KEY_ENTER) {
            Sound::playSoundEnter();
            if (highlight == 0) { // Resume 
                UI::closePopup(60, 15, saved);
                break;
            }
            else if (highlight == 1) { // Sound
                Sound::setButton();
                redrawIconSound();
            }
            else // Exit
            {
                askToExit();
                // No quit, returned
                if (!isStopped)
                    UI::popup("./data/Window/window.png", 60, 15, 348, 177);
                else {
                    UI::closePopup(60, 15, saved);
                    break;
                }
            }
        }

        if (highlight < 0)
            highlight = 2;
        else if (highlight > 2)
            highlight = 0;
    }
}

void Level::saveLvl() {
    string fileName = "./records/" + pStats.getName() + ".bin";
    fstream saveFile(fileName, ios::out | ios::binary);

    if (saveFile) {
        int len;

        // Save player's stats
        string name = pStats.getName();
        int player_money = pStats.getPlayerMoney(), player_score = pStats.getPlayerScore();

        len = name.size();
        saveFile.write(reinterpret_cast<char*>(&len), sizeof(len));
        saveFile.write(name.c_str(), len);

        saveFile.write(reinterpret_cast<char*>(&player_money), sizeof(player_money));
        saveFile.write(reinterpret_cast<char*>(&player_score), sizeof(player_score));

        // Save map name
        string map_name = m.getMapType();
        len = map_name.size();
        saveFile.write(reinterpret_cast<char*>(&len), sizeof(len));
        saveFile.write(map_name.c_str(), len);

        // Save level's stats
        saveFile.write(reinterpret_cast<char*>(&nthLevel), sizeof(nthLevel));
        saveFile.write(reinterpret_cast<char*>(&nthWave), sizeof(nthWave));

        len = tm.placed_towers.size();
        saveFile.write(reinterpret_cast<char*>(&len), sizeof(len));
        for (int i = 0; i < len; i++) {
            Tower t = tm.placed_towers[i];
            saveFile.write(reinterpret_cast<char*>(&t), sizeof(t));
        }

        saveFile.close();

    }
}

void Level::saveLeaderboard() {
    fstream file("./records/Leaderboard.bin", ios::out | ios::app | ios::binary);
    if (file) {
        // Save player's stats
        string name = pStats.getName();
        int player_money = pStats.getPlayerMoney(), player_score = pStats.getPlayerScore();

        int len = name.size();
        file.write(reinterpret_cast<char*>(&len), sizeof(len));
        file.write(name.c_str(), len);

        file.write(reinterpret_cast<char*>(&player_score), sizeof(player_score));

        file.close();
    }
}

void Level::loadLvl(const string& fileName) {
    ifstream inFile(fileName, ios::binary);
    if (!inFile) {
        return;
    }

    // Load stats
    string p_name;
    int p_name_len;
    inFile.read(reinterpret_cast<char*>(&p_name_len), sizeof(p_name_len));
    p_name.resize(p_name_len);
    inFile.read(&p_name[0], p_name_len);

    int p_money, p_score;
    inFile.read(reinterpret_cast<char*>(&p_money), sizeof(p_money));
    inFile.read(reinterpret_cast<char*>(&p_score), sizeof(p_score));

    // Load level
    string map_type;
    int map_type_len;
    inFile.read(reinterpret_cast<char*>(&map_type_len), sizeof(map_type_len));
    map_type.resize(map_type_len);
    inFile.read(&map_type[0], map_type_len);

    int n_lvl, n_wave, n_towers;
    vector<Tower> list;

    inFile.read(reinterpret_cast<char*>(&n_lvl), sizeof(n_lvl));
    inFile.read(reinterpret_cast<char*>(&n_wave), sizeof(n_wave));


    inFile.read(reinterpret_cast<char*>(&n_towers), sizeof(n_towers));
    for (int i = 0; i < n_towers; i++) {
        Tower t;
        inFile.read(reinterpret_cast<char*>(&t), sizeof(t));
        list.push_back(t);
    }

    inFile.close();

    pStats = PlayerStats(p_name, p_money, p_score);
    m.setMapType(map_type);

    for (int i = 1; i < n_lvl; i++)
        updateLvl();
    
    nthWave = n_wave;

    tm.placed_towers = list;
    for (int i = 0; i < tm.placed_towers.size(); i++)
        tm.placed_towers[i].resetCurEnemy();
}

void Level::moveBullet(Tower& t, Bullet& b, vector<Enemy>& elist, bool isExtra) {
    vector<thread> effects;
    vector<Bullet> extra_bullets;
    bool isHit = false;

    vector<vector<int>> saved;
    int i = 0;
    while (!isStopped && t.getIsShooting() == true) {
        while (isPaused)
            Sleep(100);
        if (isStopped)
            break;

        b.setPos(i);
        Point p = b.getPointInPath(b.getPosition());
        if (p.getY() < mtopLeftY) {  // y < top left of map = bullet out of map
            if (i == 0)             // If 1st point in path of bullet out of map, stop immediately
                break;
            else
                i = b.getPathSize(); // Else, restart bullet to end of path
        }
        else {
            saved = Console::createSavedFrom(map_buffer, p.getX(), p.getY() - mtopLeftY, 8, 8); // y - top_left of map (= 32) to convert from console buffer to map buffer
        
            BulletType btype = t.getBulletType();
            Direction bdir = t.getDirection();
            b.drawBullet(btype, bdir);
            Sleep(b.getSpeed());
        
            Console::writeFromSavedBuffer(saved, p.getX(), p.getY());
        
            for (int j = 0; j < elist.size(); j++) {
                Enemy& e = elist[j];
                
                if (p.isPointInRect(e.getPos(), 16, 16) && e.isAlive()) {
                    isHit = true;
                    e.setHP(e.getHP() - b.getDamage());

                    if (!isExtra) {
                        // Behavior for each type of bullet
                        if (btype == BEXPLOSIVE) {
                            ExpBullet explosive_bullet;
                            explosive_bullet.setDamage(b.getDamage());
                            explosive_bullet.setDamage(b.getSpeed());

                            explosive_bullet.explode(extra_bullets, p);
                            for (int k = 0; k < extra_bullets.size(); k++) {
                                moveBullet(t, extra_bullets[k], elist, true);
                            }
                        }
                        else if (btype == BFIRE) { // Fire <==> Poison
                            FireBullet fire_bullet;
                            fire_bullet.setDamage(b.getDamage());
                            effects.push_back(thread(&FireBullet::burnEnemy, &fire_bullet, ref(e)));
                        }
                        else if (btype == BSLOW) {
                            SlowBullet slow_bullet;
                            effects.push_back(thread(&SlowBullet::slowEnemy, & slow_bullet, ref(e)));
                        }
                    }

                    // Getting money and score after enemy dies
                    int money_bonus = 100;
                    int score = 100;
                    if (!e.isAlive()) {
                        pStats.setPlayerMoney(pStats.getPlayerMoney() + money_bonus);
                        pStats.setPlayerScore(pStats.getPlayerScore() + score);

                        pStats.displayMoney();
                        pStats.displayScore();
                    }
                }
            }
        }
        if (isExtra && isHit)
            break;

        i++;
        if (i >= b.getPathSize() || isHit)
            i = 0;

        if (isHit)
            isHit = false;
    }
    drawFromMapBuffer();

    for (int i = 0; i < effects.size(); i++)
        effects[i].join();
}

void Level::activateTower(Tower& t, vector<Enemy>& elist) {
    vector<Bullet> bullets;
    vector<thread> bulletThread;
    while (!isStopped) {
        while (isPaused) {
            Sleep(100);
        }
        if (isStopped)
            break;

        Sleep(500);
        if (t.checkEnemy(elist)) {
            if (!t.getIsShooting()) {
                t.setIsShooting(true);
                t.spawnBullet(bullets);

                int frate = t.getFRate();
                for (int i = 0; i < frate; i++) {
                    if (t.getBulletType() == BNORMAL) {
                        Sound::playSoundBasicGun();
                    }
                    if (t.getBulletType() == BEXPLOSIVE) {
                        Sound::playSoundExpGun();
                    }
                    if (t.getBulletType() == BSLOW) {
                        Sound::playSoundSlowGun();
                    }
                    if (t.getBulletType() == BFIRE) {
                        Sound::playSoundPoisonGun();
                    }
                    bulletThread.push_back(thread(&Level::moveBullet, this, ref(t), ref(bullets.back()), ref(elist), false));
             
                    Sleep(3000);
                }
            }
        }
        else
            t.setIsShooting(false);
    }

    for (int i = 0; i < bulletThread.size(); i++)
        bulletThread[i].join();
}

void Level::moveEnemy(Enemy& e) {
    vector<Point> path = wave.getPath();
    int i = 0, path_len = path.size();

    vector<vector<int>> saved;
    while (!isStopped && i < path.size()) {
        if (!e.isAlive())
            break;
        while (isPaused)
            Sleep(100);
        if (isStopped)
            break;

        e.setPosition(path[i]);
        int x = e.getPos().getX(), y = e.getPos().getY();

        saved = Console::createSavedFrom(map_buffer, x, y - 4 - mtopLeftY, 18, 18 + 4); // y - top_left of map (= 32) to convert from console buffer to map buffer
        e.drawEnemy(m.getMapType());
        Sleep(3000 / (e.getSpeed() / 10));
        Console::writeFromSavedBuffer(saved, x, y - 4);

        // Enemy reach the end of path
        if (i == path_len - 1 && e.isAlive()) {
            HomeBase& base = m.getBase();
            if (base.getHomeHealth() > 0) {
                base.decreaseHp();

                // No hp left
                if (base.getHomeHealth() == 0) {
                    isStopped = isLost = true;
                    Sound::playSoundDestroyBase();
                    Sleep(250);
                    Sound::playSoundGameOver();
                    Sleep(9000);
                }
            }
        }
        i++;                                  
    }
}

void Level::askToExit() {
    int highlight = 0;
    int c, ex;
    UI::popup("./data/Window/window.png", 60, 15, 348, 177); // Display popup with background
    while (1) {
        drawWindowConfirm(highlight);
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
            Sound::playSoundEnter();
            Sleep(250);
            if (highlight == 0) {
                askToSave();
            }
            break;
        }

        if (highlight < 0)
            highlight = 1;
        else if (highlight > 1)
            highlight = 0;
    }
}

void Level::askToSave() {
    int highlight = 0;
    int c, ex;
    UI::popup("./data/Window/window.png", 60, 15, 348, 177); // Display popup with background
    while (1) {
        drawWindowQuit(highlight);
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
            Sound::playSoundEnter();
            Sleep(250);
            if (highlight == 0)
                saveLvl();

            isStopped = true;
            isQuit = true;
            break;
        }

        if (highlight < 0)
            highlight = 1;
        else if (highlight > 1)
            highlight = 0;
    }
}

void Level::listenToKeys() {
    int choice;
    while (!isStopped) {
        choice = _getch();
        if (choice == KEY_ESCAPE) {
            isPaused = true;
            pauseLvl();
            isPaused = false;
        }
    }
}

void Level::drawLvl() {
    while (!isStopped) {
        while (isPaused)
            Sleep(100);

        Console::printScreen();
        Sleep(500);
    }
}


void Level::drawWindowPause(int highlight) {
    string button_path = "./data/Button/";
    string choices[3];
    choices[0] = "wrong";
    if (!Sound::getButton()) {
        choices[1] = "not_sound";
    }
    else {
        choices[1] = "sound";
    }
    choices[2] = "exit";
    const int numChoices = sizeof(choices) / sizeof(choices[0]);

    for (int i = 0; i < numChoices; ++i) {
        int mode = 1;
        if (i == highlight)
            mode = 2;
        string button_link = button_path + choices[i] + '_' + to_string(mode) + ".png";
        UI::drawBG(button_link, 180, 50 + 32 * i);
    }

    UI::drawChar('B', 210, 50);
    UI::drawChar('A', 226, 50);
    UI::drawChar('C', 242, 50);
    UI::drawChar('K', 258, 50);
    if (Sound::getButton()) {
        UI::drawChar('S', 210, 82);
        UI::drawChar('O', 226, 82);
        UI::drawChar('U', 242, 82);
        UI::drawChar('N', 258, 82);
        UI::drawChar('D', 276, 82);
    }
    else {
        UI::drawChar('N', 210, 82);
        UI::drawChar('O', 226, 82);
        UI::drawChar('T', 242, 82);
        UI::drawChar('S', 274, 82);
        UI::drawChar('O', 290, 82);
        UI::drawChar('U', 306, 82);
        UI::drawChar('N', 322, 82);
        UI::drawChar('D', 340, 82);
    }
    UI::drawChar('E', 210, 114);
    UI::drawChar('X', 226, 114);
    UI::drawChar('I', 242, 114);
    UI::drawChar('T', 252, 114);
    Console::printScreen();
}

void Level::redrawIconSound() {
    UI::drawBG("./data/Window/clear_char.png", 210, 82);
    UI::drawBG("./data/Window/clear_char.png", 226, 82);
    UI::drawBG("./data/Window/clear_char.png", 242, 82);
    UI::drawBG("./data/Window/clear_char.png", 274, 82);
    UI::drawBG("./data/Window/clear_char.png", 290, 82);
    UI::drawBG("./data/Window/clear_char.png", 306, 82);
    UI::drawBG("./data/Window/clear_char.png", 322, 82);
    UI::drawBG("./data/Window/clear_char.png", 240, 82);

    if (Sound::getButton()) {
        UI::drawBG("./data/Button/sound_1.png", 180, 82);
        UI::drawChar('S', 210, 82);
        UI::drawChar('O', 226, 82);
        UI::drawChar('U', 242, 82);
        UI::drawChar('N', 258, 82);
        UI::drawChar('D', 276, 82);
    }
    else {
        UI::drawBG("./data/Button/not_sound_1.png", 180, 82);
        UI::drawChar('N', 210, 82);
        UI::drawChar('O', 226, 82);
        UI::drawChar('T', 242, 82);
        UI::drawChar('S', 274, 82);
        UI::drawChar('O', 290, 82);
        UI::drawChar('U', 306, 82);
        UI::drawChar('N', 322, 82);
        UI::drawChar('D', 340, 82);
    }
    Console::printScreen();
}

void Level::drawWindowConfirm(int highlight) {
    int i = 10;
    int fix = 1;
    UI::drawChar('D', 90 + i, 60);
    UI::drawChar('O', 106 + i, 60);
    UI::drawChar('Y', 130 + i, 60);
    UI::drawChar('O', 147 + i, 60);
    UI::drawChar('U', 163 + i, 60);
    UI::drawChar('W', 187 + i, 60);
    UI::drawChar('A', 206 + i, 60);
    UI::drawChar('N', 222 + i, 60);
    UI::drawChar('T', 238 + i, 60);
    UI::drawChar('T', 262 + i, 60);
    UI::drawChar('O', 278 + i, 60);
    UI::drawChar('Q', 302 + i, 60);
    UI::drawChar('U', 318 + i, 60);
    UI::drawChar('I', 334 + i, 60);
    UI::drawChar('T', 350 + i, 60);

    string button_path = "./data/Button/";
    string choices[] = { "tick", "wrong" };
    const int numChoices = sizeof(choices) / sizeof(choices[0]);

    for (int i = 0; i < numChoices; ++i) {
        int mode = 1;
        if (i == highlight)
            mode = 2;
        string button_link = button_path + choices[i] + '_' + to_string(mode) + ".png";
        UI::drawBG(button_link, 180 + 100 * i, 112);
    }
    Console::printScreen();
}

void Level::drawWindowQuit(int highlight) {
    int i = 10;
    int fix = 1;
    UI::drawChar('D', 90 + i, 60);
    UI::drawChar('O', 106 + i, 60);
    UI::drawChar('Y', 130 + i, 60);
    UI::drawChar('O', 147 + i, 60);
    UI::drawChar('U', 163 + i, 60);
    UI::drawChar('W', 187 + i, 60);
    UI::drawChar('A', 206 + i, 60);
    UI::drawChar('N', 222 + i, 60);
    UI::drawChar('T', 238 + i, 60);
    UI::drawChar('T', 262 + i, 60);
    UI::drawChar('O', 278 + i, 60);
    UI::drawChar('S', 302 + i, 60);
    UI::drawChar('A', 318 + i, 60);
    UI::drawChar('V', 334 + i, 60);
    UI::drawChar('E', 350 + i, 60);
    
    string button_path = "./data/Button/";
    string choices[] = { "tick", "wrong" };
    const int numChoices = sizeof(choices) / sizeof(choices[0]);

    for (int i = 0; i < numChoices; ++i) {
        int mode = 1;
        if (i == highlight)
            mode = 2;
        string button_link = button_path + choices[i] + '_' + to_string(mode) + ".png";
        UI::drawBG(button_link, 180 + 100 * i, 112);
    }
    Console::printScreen();
}