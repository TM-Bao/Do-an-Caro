
#include "Menu.h"
#include "Console.h"
#include "Font.h"

int menuChoice = 0;

void DrawMenuScreen() {

    ClearScreen();

    ClearCanvas();
    const int COLOR_DEFAULT = 8;
    const int COLOR_HIGHLIGHTED = 12;
    int startX = 25; int startY = 5; int Y_SPACING = 7; int startMenu = 12;

    const char* MENU[] = { "NEW GAME", "LOAD GAME", "ABOUT", "SETTING", "EXIT" };
    const int MENU_QUANTITY = 5;

    DrawString("GAME CONSOLE", startX, startY, 11);
    for (int i = 0; i < MENU_QUANTITY; i++) {
        DrawString(MENU[i], startX, startMenu + (i + 1) * Y_SPACING, (i == menuChoice) ? COLOR_HIGHLIGHTED : COLOR_DEFAULT);
    }
    Render();
}

void ShowAbout() {
    ClearScreen();
    gotoXY(LEFT, TOP);
    std::wcout << L"CARO GAME - MERGED VERSION\n";
    std::wcout << L"Developed by [TEAM 2] & Merged by AI\n";
    std::wcout << L"Press any key to return...";
    _getch();
}
// Đang developing
void ShowSetting() {
    ClearScreen();
    gotoXY(LEFT, TOP);
    std::wcout << L"This feature is developing!! Press any key to return...";
    _getch();
}