#include "console.h"

int Console::prevBuffer[SCREEN_SIZE_Y][SCREEN_SIZE_X];
int Console::currBuffer[SCREEN_SIZE_Y][SCREEN_SIZE_X];
bool Console::isPrinting = false;

mutex Console::mtx;

void Console::setConsoleFontSize(int width, int height) {
    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(CONSOLE_FONT_INFOEX);
    cfi.nFont = 0;
    cfi.dwFontSize.X = width;   
    cfi.dwFontSize.Y = height;  
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;

    wcscpy_s(cfi.FaceName, L"Consolas");

    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
}

void Console::setFontSizeByRatio(double ratio) {
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    int fontSize = min(screenWidth, screenHeight) * ratio;

    if (fontSize < 1)
        fontSize = 1;

    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(CONSOLE_FONT_INFOEX);
    cfi.nFont = 0;
    cfi.dwFontSize.X = fontSize;
    cfi.dwFontSize.Y = fontSize;
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;

    wcscpy_s(cfi.FaceName, L"Consolas");

    SetCurrentConsoleFontEx(GetStdHandle(STD_OUTPUT_HANDLE), FALSE, &cfi);
}

void Console::setFullScreen() {
    HWND hwnd = GetConsoleWindow();
    if (hwnd != NULL) {
        SetWindowPos(hwnd, HWND_TOP, 0, 0, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN), SWP_SHOWWINDOW);
    }
}

void Console::setColor(int back_ground_color, int text_color) {
    int color_code = back_ground_color * 16 + text_color;
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color_code);
}

void Console::goToXY(SHORT posX, SHORT posY) {
    COORD Position;
    Position.X = posX;
    Position.Y = posY;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Position);
}

void Console::showCur(bool CursorVisibility) {
    CONSOLE_CURSOR_INFO ConCurIn;
    ConCurIn.dwSize = 10;
    ConCurIn.bVisible = CursorVisibility;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ConCurIn);
}

void Console::setWindowSize(SHORT width, SHORT height) {
    SMALL_RECT WindowSize;
    WindowSize.Top = 0;
    WindowSize.Left = 0;
    WindowSize.Right = height;
    WindowSize.Bottom = width;
}

void Console::hideScrollbar() {
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;

    GetConsoleScreenBufferInfo(hStdout, &csbi);

    COORD new_screen_buffer_size;
    new_screen_buffer_size.X = csbi.srWindow.Right - csbi.srWindow.Left + 1; // Columns
    new_screen_buffer_size.Y = csbi.srWindow.Bottom - csbi.srWindow.Top + 1; // Rows

    cout << csbi.srWindow.Right - csbi.srWindow.Left + 1 << " " << csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    SetConsoleScreenBufferSize(hStdout, new_screen_buffer_size);
}

void Console::setUpWindow() {
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    SetProcessDpiAwareness(PROCESS_SYSTEM_DPI_AWARE);
    // Calculate DPI scale
    double scale = GetDpiForSystem() / 96.0;

    if (screenWidth == 1440 && screenHeight == 900 && scale == 125)
        setConsoleFontSize(2, 2);
    else if (screenWidth == 1920 && screenHeight == 1080) {
        if (scale == 100)
            setConsoleFontSize(4, 4);
        else if (scale == 125)
            setConsoleFontSize(3, 3);
    }
    else if (screenWidth == 2560 && screenHeight == 1440 && scale == 150)
        setConsoleFontSize(3, 3);
    else
        setConsoleFontSize(2, 2);
    
    SetConsoleTitle(L"GAME TOWER DEFENSE");
    HWND hwnd = GetConsoleWindow();
    ShowWindow(hwnd, SW_MAXIMIZE);
    
    showCur(FALSE);
    hideScrollbar();
    setColor(BRIGHT_WHITE, BLACK);
    system("cls");
}

void Console::initBuffers() {
    memset((int*)prevBuffer, 0, SCREEN_SIZE_X * SCREEN_SIZE_Y);
    memset((int*)currBuffer, 0, SCREEN_SIZE_X * SCREEN_SIZE_Y);
}

void Console::writeBuffer(int x, int y, int code) {
    while (isPrinting)
        Sleep(100);

    currBuffer[y][x] = code;
}

void Console::swapBuffers() {
    for (int y = 0; y < SCREEN_SIZE_Y; y++)
        for (int x = 0; x < SCREEN_SIZE_X; x++)
            prevBuffer[y][x] = currBuffer[y][x];
}

void Console::clearBuffer() {
    for (int y = 0; y < SCREEN_SIZE_Y; y++)
        for (int x = 0; x < SCREEN_SIZE_X; x++)
            if (currBuffer[y][x] != 0)
                currBuffer[y][x] = 0;

    swapBuffers();
}

void Console::printScreenSlow() {
    for (int y = 0; y < SCREEN_SIZE_Y; y++)
        for (int x = 0; x < SCREEN_SIZE_X; x++)
            if (currBuffer[y][x] != prevBuffer[y][x]) {
                goToXY(x, y);
                cout << "\033[48;5;" << currBuffer[y][x] << "m"; // Tô màu nền
                cout << " "; // In ra ký tự để tạo "pixel"
                cout << "\033[48;5;15m";
            }
    swapBuffers();
}

void Console::printScreen() {
    isPrinting = true;

    ostringstream out;
    for (int y = 0; y < SCREEN_SIZE_Y; y++)
        for (int x = 0; x < SCREEN_SIZE_X; x++)
            if (currBuffer[y][x] != prevBuffer[y][x]) {
                out << "\033[" << y + 1 << ";" << x + 1 << "H";
                out << "\033[48;5;" << currBuffer[y][x] << "m"; // Draw background color
                out << " "; // Output empty char to create 'pixel'
                out << "\033[48;5;15m"; 
            }

    Sleep(200);
    mtx.lock();
    cout << out.str();
    cout.flush();
    mtx.unlock();
    
    swapBuffers();
    isPrinting = false;
}

void Console::printScreenSmall(int x1, int y1, int width, int height) {
    //isPrinting = true;
    for (int y = y1; y < y1 + height; y++)
        for (int x = x1; x < x1 + width; x++)
            if (currBuffer[y][x] != prevBuffer[y][x]) {
                mtx.lock();
                goToXY(x, y);
                cout << "\033[48;5;" << currBuffer[y][x] << "m"; // Draw background color
                cout << " "; // Output empty char to create 'pixel'
                cout << "\033[48;5;15m";
                mtx.unlock();
            }
    cout.flush();
    swapBuffers();
    //isPrinting = false;
}

void Console::printScreenSaved(vector<vector<int>>& saved, int x1, int y1) {
    //isPrinting = true;
    for (int y = y1; y < y1 + saved.size(); y++)
        for (int x = x1; x < x1 + saved[0].size(); x++) {
            mtx.lock();
            goToXY(x, y);
            cout << "\033[48;5;" << saved[y - y1][x - x1] << "m"; // Draw background color
            cout << " "; // Output empty char to create 'pixel'
            cout << "\033[48;5;15m";
            mtx.unlock();
        }
    cout.flush();
    swapBuffers();
    //isPrinting = false;
}

void Console::clearScreen() {
    system("cls");
    clearBuffer();
}

void Console::createSavedBuffer(vector<vector<int>>& savedBuffer, int x0, int y0, int w, int h) {
    savedBuffer.resize(h);
    for (int i = 0; i < h; i++)
        savedBuffer[i].resize(w);

    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            savedBuffer[y][x] = currBuffer[y + y0][x + x0];
}

vector<vector<int>> Console::createSavedFrom(vector<vector<int>>& src, int x0, int y0, int w, int h) {
    vector<vector<int>> result;
    result.resize(h);
    for (int i = 0; i < h; i++)
        result[i].resize(w);

    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            result[y][x] = src[y + y0][x + x0];

    return result;
}

void Console::writeFromSavedBuffer(const vector<vector<int>>& savedBuffer, int x0, int y0) {
    if (savedBuffer.empty())
        return;

    int h = savedBuffer.size(), w = savedBuffer[0].size();

    for (int y = 0; y < h; y++)
        for (int x = 0; x < w; x++)
            if (currBuffer[y + y0][x + x0] != savedBuffer[y][x])
                writeBuffer(x + x0, y + y0, savedBuffer[y][x]);
}

