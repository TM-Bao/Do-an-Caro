#include "View.h"
#include "Console.h"
#include <iostream> 
#include <string>

void PrintCell(int i, int j, Player player) {

    int startX = LEFT + 6 * j;
    int startY = TOP + 3 * i;
    const wchar_t BLOCK = L'\u2588'; //Xét khối để vẽ X và O

  
    int bg_color = ((i + j) % 2 == 0) ? 15 : 7; 

    if (player == X) {
 
        setColor(12, bg_color);

        gotoXY(startX + 2, startY);     std::wcout << BLOCK;
        gotoXY(startX + 4, startY);     std::wcout << BLOCK;
        gotoXY(startX + 3, startY + 1); std::wcout << BLOCK;
        gotoXY(startX + 2, startY + 2); std::wcout << BLOCK;
        gotoXY(startX + 4, startY + 2); std::wcout << BLOCK;

    }
    else if (player == O) {

        setColor(9, bg_color);

  
        gotoXY(startX + 2, startY);     std::wcout << BLOCK;
        gotoXY(startX + 3, startY);     std::wcout << BLOCK;
        gotoXY(startX + 4, startY);     std::wcout << BLOCK;
        gotoXY(startX + 2, startY + 1); std::wcout << BLOCK;
        gotoXY(startX + 4, startY + 1); std::wcout << BLOCK;
        gotoXY(startX + 2, startY + 2); std::wcout << BLOCK;
        gotoXY(startX + 3, startY + 2); std::wcout << BLOCK;
        gotoXY(startX + 4, startY + 2); std::wcout << BLOCK;
    }



    setColor(7, 0); 
}

void DrawChessBoard(int size) {
    ClearScreen();
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int bg_color = ((i + j) % 2 == 0) ? 15 : 7;
            setColor(0, bg_color);
            // Vẽ ô 6x3
            gotoXY(LEFT + 6 * j, TOP + 3 * i);     std::wcout << L"      ";
            gotoXY(LEFT + 6 * j, TOP + 3 * i + 1); std::wcout << L"      ";
            gotoXY(LEFT + 6 * j, TOP + 3 * i + 2); std::wcout << L"      ";
        }
    }
    setColor(7, 0);
}

void DrawInfoBox(int x, int y, int width, int textColor, int bgColor, const std::string& line1, const std::string& line2) {
    setColor(textColor, bgColor);
    for (int i = 0; i < 4; ++i) {
        gotoXY(x, y + i);
        std::wstring w_line(width, L' ');
        std::wcout << w_line;
    }
    gotoXY(x + (width - line1.length()) / 2, y + 1); std::wcout << std::wstring(line1.begin(), line1.end()).c_str();
    gotoXY(x + (width - line2.length()) / 2, y + 2); std::wcout << std::wstring(line2.begin(), line2.end()).c_str();
}

void DrawPlayerInfo(bool turn) {
//Bàn cờ 6x3
    int infoX = LEFT + BOARD_SIZE * 6 + 6;
    int infoY = TOP + 1;
    int boxWidth = 28;

    setColor(0, 15);
    gotoXY(infoX, infoY);     std::wcout << L"============================";
    gotoXY(infoX, infoY + 1); std::wcout << L"      PLAYER INFORMATION    ";
    gotoXY(infoX, infoY + 2); std::wcout << L"============================";

 
    int playerX_BG = turn ? 12 : 8;
    int playerO_BG = !turn ? 9 : 8;


    DrawInfoBox(infoX, infoY + 4, boxWidth, 15, playerX_BG, "[X] Player 1", "(Red)");
    DrawInfoBox(infoX, infoY + 9, boxWidth, 15, playerO_BG, "[O] Player 2", "(Blue)");
    setColor(7, 0);
}

void ShowWinner(int winner) {
//Thông báo thắng, hòa, thua
    gotoXY(0, TOP + BOARD_SIZE * 3 + 3);
    if (winner == X) std::wcout << L"PLAYER 1 WINS!\n";
    else if (winner == O) std::wcout << L"PLAYER 2 WINS!\n";
    else std::wcout << L"IT'S A DRAW!\n";
    std::wcout << L"PRESS Y TO PLAY AGAIN, ANY OTHER KEY TO RETURN TO MENU ";
}