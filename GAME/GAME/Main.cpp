#include "Global.h"
#include "Console.h"
#include "Menu.h"
#include "Game.h"
#include <iostream>


int main() {
    SetConsoleFont();
    //SetConsoleOutputCP(65001);
    SetWindowSize(140, 40);
    SetScreenBufferSize(150, 60);
    _setmode(_fileno(stdout), _O_U16TEXT);
    SetDefaultConsoleColor(0, 15);
    const int MENU_QUANTITY = 5;

    while (true) {
        DrawMenuScreen();

        while (true) {
            int command = toupper(_getch());
            if (command == 'W' || command == 72) {
                menuChoice = (menuChoice == 0) ? MENU_QUANTITY - 1 : menuChoice - 1;
                DrawMenuScreen();
            }
            else if (command == 'S' || command == 80) {
                menuChoice = (menuChoice == MENU_QUANTITY - 1) ? 0 : menuChoice + 1;
                DrawMenuScreen();
            }
            else if (command == 13) {
                break;
            }
        }

        switch (menuChoice) {
        case 0:
            startGame();
            runGameLoop();
            break;
        case 1:
            loadGameAndPlay("save.txt");
            break;
        case 2:
            ShowAbout();
            break;
        case 3:
            ShowSetting();
            break;
        case 4:
            ClearScreen();
            return 0;
        }
    }
    return 0;
}