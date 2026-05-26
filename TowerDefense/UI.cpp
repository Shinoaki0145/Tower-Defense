#include "UI.h"

using namespace std;

void UI::setPixelForBG(int x, int y, const Color& c) {
    // Use ANSI code to print color
    int  colorIndex = 16 + (36 * (c.r * 6 / 256)) + (6 * (c.g * 6 / 256)) + (c.b * 6 / 256);
    if (c.a != 0)
        Console::writeBuffer(x, y, colorIndex);
}

void UI::drawBG(const string& img_file, int x0, int y0) {
    int width, height, channels;
    unsigned char* data = stbi_load(img_file.c_str(), &width, &height, &channels, 4);

    if (data) {
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                int idx = (y * width + x) * channels;
                int r = data[idx];
                int g = data[idx + 1];
                int b = data[idx + 2];
                int a = data[idx + 3];
                // Print colored pixel
                Color color(data[idx], data[idx + 1], data[idx + 2], data[idx + 3]); // Create Color from RGBA
                setPixelForBG(x + x0, y + y0, color);
            }
        }
        stbi_image_free(data);
    }
}

void UI::drawChar(char c, int x, int y, int mode) {
    string letter_path = "./data/Alphabet/";
    string number_path = "./data/Number/";
    switch (c)
    {
        case 'A':
        case 'a':
            drawBG(letter_path + "A_" + to_string(mode) + ".png", x, y);
            break;
        case 'B':
        case 'b':
            drawBG(letter_path + "B_" + to_string(mode) + ".png", x, y);
            break;
        case 'C':
        case 'c':
            drawBG(letter_path + "C_" + to_string(mode) + ".png", x, y);
            break;
        case 'D':
        case 'd':
            drawBG(letter_path + "D_" + to_string(mode) + ".png", x, y);
            break;
        case 'E':
        case 'e':
            drawBG(letter_path + "E_" + to_string(mode) + ".png", x, y);
            break;
        case 'F':
        case 'f':
            drawBG(letter_path + "F_" + to_string(mode) + ".png", x, y);
            break;
        case 'G':
        case 'g':
            drawBG(letter_path + "G_" + to_string(mode) + ".png", x, y);
            break;
        case 'H':
        case 'h':
            drawBG(letter_path + "H_" + to_string(mode) + ".png", x, y);
            break;
        case 'I':
        case 'i':
            drawBG(letter_path + "I_" + to_string(mode) + ".png", x, y);
            break;
        case 'J':
        case 'j':
            drawBG(letter_path + "J_" + to_string(mode) + ".png", x, y);
            break;
        case 'K':
        case 'k':
            drawBG(letter_path + "K_" + to_string(mode) + ".png", x, y);
            break;
        case 'L':
        case 'l':
            drawBG(letter_path + "L_" + to_string(mode) + ".png", x, y);
            break;
        case 'M':
        case 'm':
            drawBG(letter_path + "M_" + to_string(mode) + ".png", x, y);
            break;
        case 'N':
        case 'n':
            drawBG(letter_path + "N_" + to_string(mode) + ".png", x, y);
            break;
        case 'O':
        case 'o':
            drawBG(letter_path + "O_" + to_string(mode) + ".png", x, y);
            break;
        case 'P':
        case 'p':
            drawBG(letter_path + "P_" + to_string(mode) + ".png", x, y);
            break;
        case 'Q':
        case 'q':
            drawBG(letter_path + "Q_" + to_string(mode) + ".png", x, y);
            break;
        case 'R':
        case 'r':
            drawBG(letter_path + "R_" + to_string(mode) + ".png", x, y);
            break;
        case 'S':
        case 's':
            drawBG(letter_path + "S_" + to_string(mode) + ".png", x, y);
            break;
        case 'T':
        case 't':
            drawBG(letter_path + "T_" + to_string(mode) + ".png", x, y);
            break;
        case 'U':
        case 'u':
            drawBG(letter_path + "U_" + to_string(mode) + ".png", x, y);
            break;
        case 'V':
        case 'v':
            drawBG(letter_path + "V_" + to_string(mode) + ".png", x, y);
            break;
        case 'W':
        case 'w':
            drawBG(letter_path + "W_" + to_string(mode) + ".png", x, y);
            break;
        case 'X':
        case 'x':
            drawBG(letter_path + "X_" + to_string(mode) + ".png", x, y);
            break;
        case 'Y':
        case 'y':
            drawBG(letter_path + "Y_" + to_string(mode) + ".png", x, y);
            break;
        case 'Z':
        case 'z':
            drawBG(letter_path + "Z_" + to_string(mode) + ".png", x, y);
            break;
        case '0':
            drawBG(number_path + "0_" + to_string(mode) + ".png", x, y);
            break;
        case '1':
            drawBG(number_path + "1_" + to_string(mode) + ".png", x, y);
            break;
        case '2':
            drawBG(number_path + "2_" + to_string(mode) + ".png", x, y);
            break;
        case '3':
            drawBG(number_path + "3_" + to_string(mode) + ".png", x, y);
            break;
        case '4':
            drawBG(number_path + "4_" + to_string(mode) + ".png", x, y);
            break;
        case '5':
            drawBG(number_path + "5_" + to_string(mode) + ".png", x, y);
            break;
        case '6':
            drawBG(number_path + "6_" + to_string(mode) + ".png", x, y);
            break;
        case '7':
            drawBG(number_path + "7_" + to_string(mode) + ".png", x, y);
            break;
        case '8':
            drawBG(number_path + "8_" + to_string(mode) + ".png", x, y);
            break;
        case '9':
            drawBG(number_path + "9_" + to_string(mode) + ".png", x, y);
            break;
    }
}

void UI::drawWord(const string& word, int x0, int y0) {
    for (int i = 0; i < word.size(); i++)
        UI::drawChar(word[i], x0 + i * 18, y0);
}

void UI::popup(const string& bgImageFile, int posX, int posY, int width, int height) {
    vector<vector<int>> savedBuffer;
    Console::createSavedBuffer(savedBuffer, posX, posY, width, height);
    drawBG(bgImageFile, posX + 1, posY + 1);
    Console::printScreen();
}


void UI::closePopup(int posX, int posY, const vector<vector<int>>& savedBuffer) {
    Console::writeFromSavedBuffer(savedBuffer, posX, posY);
    Console::printScreen();
}