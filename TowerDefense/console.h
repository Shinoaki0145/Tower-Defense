#pragma once

#include <conio.h>
#include <Windows.h>
#include <iostream>
#include <stdlib.h>
#include <vector>
#include <sstream>
#include <string>
#include <cstring> // ->memset, memcpy
#include <cstdint>
#include <thread>
#include <mutex>
#include <shellscalingapi.h>

#pragma comment(lib, "Shcore.lib")

#define KEY_UP 72
#define KEY_DOWN 80
#define KEY_LEFT 75
#define KEY_RIGHT 77
#define KEY_ENTER 13
#define KEY_ESCAPE 27
#define KEY_SPACE 32
#define KEY_BACKSPACE 8

// Colors
#define BLACK 0      
#define BLUE 1       
#define GREEN 2      
#define AQUA 3       
#define RED 4        
#define PURPLE 5     
#define YELLOW 6     
#define WHITE 7   
#define GRAY 8
#define LIGHT_BLUE 9
#define LIGHT_GREEN 10
#define LIGHT_AQUA 11
#define LIGHT_RED 12
#define LIGHT_PURPLE 13
#define LIGHT_YELLOW 14
#define BRIGHT_WHITE 15

#define SCREEN_SIZE_X 474
#define SCREEN_SIZE_Y 246

using namespace std;

class Console
{
	static int prevBuffer[SCREEN_SIZE_Y][SCREEN_SIZE_X];
	static int currBuffer[SCREEN_SIZE_Y][SCREEN_SIZE_X];
	static bool isPrinting;
public:
	static mutex mtx;
	static void setConsoleFontSize(int width, int height);
	static void setFontSizeByRatio(double);
	static void setFullScreen();
	static void setColor(int back_ground_colour, int text_color);
	static void goToXY(SHORT posX, SHORT posY);
	static void showCur(bool CursorVisibility);
	static void setWindowSize(SHORT width, SHORT height);
	static void hideScrollbar();
	static void setUpWindow();
	static void initBuffers();
	static void writeBuffer(int x, int y, int val);
	static void swapBuffers();
	static void clearBuffer();
	static void printScreen();
	static void printScreenSlow();
	static void printScreenSmall(int y, int x, int width, int height);
	static void printScreenSaved(vector<vector<int>>& saved, int x, int y);
	static void clearScreen();
	static void createSavedBuffer(vector<vector<int>>&, int x0, int y0, int w, int h);
	static vector<vector<int>> createSavedFrom(vector<vector<int>>&, int x0, int y0, int w, int h);
	static void writeFromSavedBuffer(const vector<vector<int>>&, int x0, int y0);
};
