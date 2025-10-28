#include "Console.h"

void SetDefaultConsoleColor(int text, int background) {
    HANDLE hconsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hconsole, (background << 4) | text);
}

void ShowScrollbar(BOOL Show)
{
    HWND Hwnd = GetConsoleWindow();
    ShowScrollBar(Hwnd, SB_BOTH, Show);
}


void SetScreenBufferSize(SHORT width, SHORT height)
{
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);

    COORD NewSize;
    NewSize.X = width;
    NewSize.Y = height;

    SetConsoleScreenBufferSize(hStdout, NewSize);
}

void SetWindowSize(SHORT width, SHORT height) {
    HANDLE hStdout = GetStdHandle(STD_OUTPUT_HANDLE);
    HWND consoleWindow = GetConsoleWindow();


    SMALL_RECT WindowSize;
    WindowSize.Top = 0;
    WindowSize.Left = 0;
    WindowSize.Right = width;
    WindowSize.Bottom = height;

    SetConsoleWindowInfo(hStdout, 1, &WindowSize); 


    LONG style = GetWindowLong(consoleWindow, GWL_STYLE);
    style = style & ~(WS_MAXIMIZEBOX) & ~(WS_THICKFRAME);
    SetWindowLong(consoleWindow, GWL_STYLE, style);

    ShowScrollbar(FALSE);
}

void gotoXY(int pX, int pY) {
    COORD coord;
    coord.X = pX;
    coord.Y = pY;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void setColor(int text, int background) {
    HANDLE hconsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hconsole, (background << 4) | text);
}

void ClearScreen() {

    setColor(0, 15);
    system("cls");
}
//Fix lỗi vỡ màn hình khi phóng to exe
void SetConsoleFont() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_FONT_INFOEX cfi;
    cfi.cbSize = sizeof(cfi);
    cfi.nFont = 0;
    cfi.dwFontSize.X = 0; 
    cfi.dwFontSize.Y = 16; 
    cfi.FontFamily = FF_DONTCARE;
    cfi.FontWeight = FW_NORMAL;


    wcscpy_s(cfi.FaceName, L"Lucida Console");

    SetCurrentConsoleFontEx(hConsole, FALSE, &cfi);
}
