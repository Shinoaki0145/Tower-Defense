#pragma once

#include "stb_image.h"
#include "console.h"

using namespace std;

struct Color {
	int r, g, b, a;

	Color(int red, int green, int blue, int alpha = 255) : r(red), g(green), b(blue), a(alpha) {} // Constructor
};

struct UI
{
	static void setPixelForBG(int x, int y, const Color& color);
	static void drawBG(const string&, int x, int y);
	static void popup(const string& bgImageFile, int posX, int posY, int width, int height);
	static void closePopup(int posX, int posY, const vector<vector<int>>& savedBuffer);
	static void drawChar(char, int x, int y, int mode = 1);
	static void drawWord(const string&, int, int);
};