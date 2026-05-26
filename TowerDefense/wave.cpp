#include "wave.h"

Wave::Wave() {
    nTypes = 6;
    erate.resize(nTypes);

    erate[0] = 2; // normal enemy
    erate[1] = 1; //goblin
    erate[2] = 1; //boss
    erate[3] = 0; //other1
    erate[4] = -1; //other2
    erate[5] = -2; //other3
}

int Wave::getNoEnemies() {
    int cnt = 0;
    for (int i = 0; i < nTypes; i++)
        if (erate[i] > 0)
            cnt += erate[i];
    return cnt;
}

int Wave::getNoTypes() {
    return nTypes;
}

vector<int>& Wave::getRate() {
    return erate;
}

void Wave::createPath(const string& mapName) {
    if (mapName == "leaf") {
        epath.push_back({ 2,  51 + 32});
        epath.push_back({ 13, 51 + 32});
        epath.push_back({ 24, 51 + 32});
        epath.push_back({ 35, 51 + 32});
        epath.push_back({ 46, 51 + 32});
        epath.push_back({ 57, 51 + 32});
        epath.push_back({ 68, 51 + 32});
        epath.push_back({ 79, 51 + 32});
        epath.push_back({ 90, 51 + 32});
        epath.push_back({ 90, 62 + 32});
        epath.push_back({ 90, 73 + 32});
        epath.push_back({ 90, 84 + 32});
        epath.push_back({ 90, 95 + 32});
        epath.push_back({ 90, 106 + 32 });
        epath.push_back({ 90, 117 + 32 });
        epath.push_back({ 90, 128 + 32 });
        epath.push_back({ 90, 139 + 32 });
        epath.push_back({ 90, 150 + 32 });
        epath.push_back({ 90, 161 + 32 });
        epath.push_back({ 101, 161 + 32 });
        epath.push_back({ 112, 161 + 32 });
        epath.push_back({ 123, 161 + 32 });
        epath.push_back({ 134, 161 + 32 });
        epath.push_back({ 145, 161 + 32 });
        epath.push_back({ 156, 161 + 32 });
        epath.push_back({ 167, 161 + 32 });
        epath.push_back({ 178, 161 + 32 });
        epath.push_back({ 189, 161 + 32 });
        epath.push_back({ 200, 161 + 32 });
        epath.push_back({ 202, 150 + 32 });
        epath.push_back({ 202, 139 + 32 });
        epath.push_back({ 202, 128 + 32 });
        epath.push_back({ 202, 117 + 32 });
        epath.push_back({ 202, 106 + 32 });
        epath.push_back({ 202, 95 + 32 });
        epath.push_back({ 202, 84 + 32 });
        epath.push_back({ 202, 73 + 32 });
        epath.push_back({ 202, 62 + 32 });
        epath.push_back({ 202, 51 + 32 });
        epath.push_back({ 202, 40 + 32 });
        epath.push_back({ 202, 29 + 32 });
        epath.push_back({ 202, 18 + 32 });
        epath.push_back({ 202, 7 + 32});
        epath.push_back({ 213, 7 + 32});
        epath.push_back({ 225, 7 + 32});
        epath.push_back({ 235, 7 + 32});
        epath.push_back({ 246, 7 + 32});
        epath.push_back({ 257, 7 + 32});
        epath.push_back({ 268, 7 + 32});
        epath.push_back({ 279, 7 + 32});
        epath.push_back({ 290, 7 + 32});
        epath.push_back({ 291, 18 + 32 });
        epath.push_back({ 291, 29 + 32 });
        epath.push_back({ 291, 40 + 32 });
        epath.push_back({ 291, 51 + 32 });
        epath.push_back({ 291, 62 + 32 });
        epath.push_back({ 291, 73 + 32 });
        epath.push_back({ 291, 84 + 32 });
        epath.push_back({ 291, 95 + 32 });
        epath.push_back({ 302, 101 + 32 });
        epath.push_back({ 313, 101 + 32 });
        epath.push_back({ 324, 101 + 32 });
        epath.push_back({ 335, 101 + 32 });
        epath.push_back({ 346, 101 + 32 });
        epath.push_back({ 357, 101 + 32 });
        epath.push_back({ 368, 101 + 32 });
        epath.push_back({ 376, 101 + 32 });

        path_list.push_back(epath);
    }
    else if (mapName == "aqua") {
        // First path
        epath.push_back({ 2, 87 + 32});
        epath.push_back({ 13, 87 + 32 });
        epath.push_back({ 24, 87 + 32 });
        epath.push_back({ 35, 87 + 32 });
        epath.push_back({ 46, 87 + 32 });
        epath.push_back({ 57, 87 + 32 });
        epath.push_back({ 68, 87 + 32 });
        epath.push_back({ 79, 87 + 32 });
        epath.push_back({ 90, 87 + 32 });
        epath.push_back({ 102, 87 + 32});

        epath.push_back({ 102, 76 + 32 });
        epath.push_back({ 102, 65 + 32 });
        epath.push_back({ 102, 54 + 32 });
        epath.push_back({ 102, 43 + 32 });
        epath.push_back({ 102, 32 + 32 });
        epath.push_back({ 102, 22 + 32});
        
        epath.push_back({ 113, 22 + 32});
        epath.push_back({ 124, 22 + 32 });
        epath.push_back({ 135, 22 + 32 });
        epath.push_back({ 146, 22 + 32 });
        epath.push_back({ 157, 22 + 32 });
        epath.push_back({ 168, 22 + 32 });
        epath.push_back({ 179, 22 + 32 });
        epath.push_back({ 182, 22 + 32 });
        epath.push_back({ 193, 22 + 32 });
        epath.push_back({ 204, 22 + 32 });
        epath.push_back({ 215, 22 + 32 });
        epath.push_back({ 226, 22 + 32 });
        epath.push_back({ 237, 22 + 32 });
        epath.push_back({ 248, 22 + 32 });
        epath.push_back({ 259, 22 + 32 });
        epath.push_back({ 260, 22 + 32 });
        epath.push_back({ 271, 22 + 32 });
        epath.push_back({ 282, 22 + 32 });

        epath.push_back({ 282 , 33 + 32});
        epath.push_back({ 282 , 44 + 32 });
        epath.push_back({ 282 , 55 + 32 });
        epath.push_back({ 282 , 66 + 32 });
        epath.push_back({ 282 , 77 + 32 });
        epath.push_back({ 282 , 90 + 32 });

        epath.push_back({ 293 , 90 + 32});
        epath.push_back({ 304 , 90 + 32 });
        epath.push_back({ 315 , 90 + 32 });
        epath.push_back({ 326 , 90 + 32 });
        epath.push_back({ 337 , 90 + 32 });
        epath.push_back({ 348 , 90 + 32 });
        epath.push_back({ 359 , 90 + 32 });
        epath.push_back({ 372 , 90 + 32 });

        path_list.push_back(epath);
        epath.clear();

        // Second path
        epath.push_back({ 2, 87 + 32 });
        epath.push_back({ 13, 87 + 32 });
        epath.push_back({ 24, 87 + 32 });
        epath.push_back({ 35, 87 + 32 });
        epath.push_back({ 46, 87 + 32 });
        epath.push_back({ 57, 87 + 32 });
        epath.push_back({ 68, 87 + 32 });
        epath.push_back({ 79, 87 + 32 });
        epath.push_back({ 90, 87 + 32 });
        epath.push_back({ 102, 87 + 32 });

        epath.push_back({ 102, 98 + 32 });
        epath.push_back({ 102, 109 + 32 });
        epath.push_back({ 102, 120 + 32 });
        epath.push_back({ 102, 129 + 32});

        epath.push_back({ 113, 129 + 32 });
        epath.push_back({ 124, 129 + 32 });
        epath.push_back({ 135, 129 + 32 });
        epath.push_back({ 146, 129 + 32});

        epath.push_back({ 146, 140 + 32 });
        epath.push_back({ 146, 151 + 32 });
        epath.push_back({ 146, 162 + 32 });
        epath.push_back({ 146, 173 + 32});
        epath.push_back({ 146, 189 + 32 });

        epath.push_back({ 157, 189 + 32 });
        epath.push_back({ 168, 189 + 32 });
        epath.push_back({ 179, 189 + 32 });
        epath.push_back({ 190, 189 + 32 });
        epath.push_back({ 201, 189 + 32});
        epath.push_back({ 212, 189 + 32 });
        epath.push_back({ 223, 189 + 32 });
        epath.push_back({ 234, 189 + 32 });
        epath.push_back({ 245, 189 + 32 });
        epath.push_back({ 253, 189 + 32 });

        epath.push_back({ 253, 178 + 32});
        epath.push_back({ 253, 167 + 32 });
        epath.push_back({ 253, 156 + 32 });
        epath.push_back({ 253, 145 + 32 });
        epath.push_back({ 253, 134 + 32 });
        epath.push_back({ 253, 123 + 32 });
        epath.push_back({ 253, 117 + 32 });

        epath.push_back({ 264, 117 + 32});
        epath.push_back({ 275, 117 + 32 });
        epath.push_back({ 286, 117 + 32 });
        epath.push_back({ 297, 117 + 32 });
        epath.push_back({ 308, 117 + 32 });
        epath.push_back({ 319, 117 + 32 });
        epath.push_back({ 330, 117 + 32 });
        epath.push_back({ 341, 117 + 32 });
        epath.push_back({ 352, 117 + 32 });
        epath.push_back({ 363, 117 + 32 });
        epath.push_back({ 372, 117 + 32 });

        path_list.push_back(epath);
    }
    else if (mapName == "fire") {
        epath.push_back({ 66, 184 + 32 });
        epath.push_back({ 66, 173 + 32 });
        epath.push_back({ 66, 162 + 32 });
        epath.push_back({ 66, 151 + 32 });
        epath.push_back({ 66, 140 + 32 });
        epath.push_back({ 66, 129 + 32 });
        epath.push_back({ 66, 118 + 32 });
        epath.push_back({ 66, 107 + 32 });
        epath.push_back({ 66, 96 + 32 });
        epath.push_back({ 66, 85 + 32 });
        epath.push_back({ 66, 74 + 32 });
        epath.push_back({ 66, 63 + 32 });
        epath.push_back({ 66, 52 + 32});

        epath.push_back({ 77, 52 + 32 });
        epath.push_back({ 88, 52 + 32 });
        epath.push_back({ 99, 52 + 32 });
        epath.push_back({ 110, 52 + 32 });
        epath.push_back({ 121, 52 + 32 });
        epath.push_back({ 132, 52 + 32 });
        epath.push_back({ 143, 52 + 32 });
        epath.push_back({ 154, 52 + 32 });
        epath.push_back({ 168, 52 + 32 });

        epath.push_back({ 168, 63 + 32});
        epath.push_back({ 168, 74 + 32 });
        epath.push_back({ 168, 85 + 32 });
        epath.push_back({ 168, 96 + 32 });
        epath.push_back({ 168, 107 + 32 });
        epath.push_back({ 168, 118 + 32 });
        epath.push_back({ 168, 129 + 32 });
        epath.push_back({ 168, 140 + 32 });
        epath.push_back({ 168, 151 + 32 });

        epath.push_back({ 168, 157 + 32});
        epath.push_back({ 179, 157 + 32 });
        epath.push_back({ 190, 157 + 32 });
        epath.push_back({ 201, 157 + 32 });
        epath.push_back({ 212, 157 + 32 });
        epath.push_back({ 223, 157 + 32 });
        epath.push_back({ 234, 157 + 32 });
        epath.push_back({ 245, 157 + 32 });
        epath.push_back({ 256, 157 + 32 });
        epath.push_back({ 267, 157 + 32 });
        epath.push_back({ 278, 157 + 32 });
        epath.push_back({ 289, 157 + 32 });
        epath.push_back({ 300, 157 + 32 });
        epath.push_back({ 313, 157 + 32 });

        epath.push_back({ 313, 146 + 32});
        epath.push_back({ 313, 135 + 32 });
        epath.push_back({ 313, 124 + 32 });
        epath.push_back({ 313, 113 + 32 });
        epath.push_back({ 313, 102 + 32 });
        epath.push_back({ 313, 90 + 32 });

        epath.push_back({ 324, 90 + 32});
        epath.push_back({ 335, 90 + 32 });
        epath.push_back({ 346, 90 + 32 });
        epath.push_back({ 357, 90 + 32 });
        epath.push_back({ 368, 90 + 32 });
        epath.push_back({ 379, 90 + 32 });
        epath.push_back({ 390, 90 + 32 });
        epath.push_back({ 397, 90 + 32});

        path_list.push_back(epath);
    }
}

vector<Point>& Wave::getPath() {
    if (path_list.size() == 1)
        return epath;

    return path_list[rand() % path_list.size()];
}

vector<vector<Point>>& Wave::getPathList() {
    return path_list;
}

Enemy Wave::spawnEnemy(int i) {
    Point start = epath[0];
                                                            
    EnemyType type = Enemy::IndexToType(i);
    Enemy e(type, start);
    
    return e;
}

void Wave::updateWave() {
    for (int i = 0; i < nTypes; i++)
        if (erate[i] > 0 && erate[i] <= 3)
            erate[i]++;
}

void Wave::upgradeWave() {
    for (int i = 0; i < nTypes; i++)
        erate[i]++;
}