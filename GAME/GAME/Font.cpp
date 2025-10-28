
#include "Font.h"
#include "Console.h"
#include <windows.h>

const int CANVAS_WIDTH_FONT = 120;
const int CANVAS_HEIGHT_FONT = 60;
int canvas[CANVAS_HEIGHT_FONT][CANVAS_WIDTH_FONT];

void PutPixel(int x, int y, int color) {
    if (x >= 0 && x < CANVAS_WIDTH_FONT && y >= 0 && y < CANVAS_HEIGHT_FONT) {
        canvas[y][x] = color;
    }
}
//Vẽ chữ menu
const int font_A[5][4] = { {0,1,1,0},{1,0,0,1},{1,1,1,1},{1,0,0,1},{1,0,0,1} };
const int font_B[5][4] = { {1,1,1,0},{1,0,0,1},{1,1,1,1},{1,0,0,1},{1,1,1,0} };
const int font_C[5][4] = { {0,1,1,1},{1,0,0,0},{1,0,0,0},{1,0,0,0},{0,1,1,1} };
const int font_D[5][4] = { {1,1,1,0},{1,0,0,1},{1,0,0,1},{1,0,0,1},{1,1,1,0} };
const int font_E[5][4] = { {1,1,1,1},{1,0,0,0},{1,1,1,1},{1,0,0,0},{1,1,1,1} };
const int font_F[5][4] = { {1,1,1,1},{1,0,0,0},{1,1,1,1},{1,0,0,0},{1,0,0,0} };
const int font_G[5][4] = { {0,1,1,1},{1,0,0,0},{1,0,1,1},{1,0,0,1},{0,1,1,1} };
const int font_H[5][4] = { {1,0,0,1},{1,0,0,1},{1,1,1,1},{1,0,0,1},{1,0,0,1} };
const int font_I[5][4] = { {1,1,1,1},{0,1,1,0},{0,1,1,0},{0,1,1,0},{1,1,1,1} };
const int font_L[5][4] = { {1,0,0,0},{1,0,0,0},{1,0,0,0},{1,0,0,0},{1,1,1,1} };
const int font_M[5][4] = { {1,0,0,1},{1,1,1,1},{1,0,1,1},{1,0,0,1},{1,0,0,1} };
const int font_N[5][4] = { {1,0,0,1},{1,1,0,1},{1,0,1,1},{1,0,0,1},{1,0,0,1} };
const int font_O[5][4] = { {0,1,1,0},{1,0,0,1},{1,0,0,1},{1,0,0,1},{0,1,1,0} };
const int font_S[5][4] = { {0,1,1,1},{1,0,0,0},{1,1,1,1},{0,0,0,1},{1,1,1,0} };
const int font_T[5][4] = { {1,1,1,1},{0,1,1,0},{0,1,1,0},{0,1,1,0},{0,1,1,0} };
const int font_U[5][4] = { {1,0,0,1},{1,0,0,1},{1,0,0,1},{1,0,0,1},{1,1,1,1} };
const int font_W[5][4] = { {1,0,0,1},{1,0,0,1},{1,1,1,1},{1,1,1,1},{1,0,0,1} };
const int font_X[5][4] = { {1,0,0,1},{0,1,1,0},{0,1,1,0},{0,1,1,0},{1,0,0,1} };

void DrawChar(char c, int StartX, int StartY, int Color) {
    const int FONT_WIDTH = 4;
    const int FONT_HEIGHT = 5;
    const int (*font_data)[FONT_WIDTH] = nullptr;
    switch (toupper(c)) {
    case 'A': font_data = font_A; break; case 'B': font_data = font_B; break;
    case 'C': font_data = font_C; break; case 'D': font_data = font_D; break;
    case 'E': font_data = font_E; break; case 'F': font_data = font_F; break;
    case 'G': font_data = font_G; break; case 'H': font_data = font_H; break;
    case 'I': font_data = font_I; break; case 'L': font_data = font_L; break;
    case 'M': font_data = font_M; break; case 'N': font_data = font_N; break;
    case 'O': font_data = font_O; break; case 'S': font_data = font_S; break;
    case 'T': font_data = font_T; break; case 'U': font_data = font_U; break;
    case 'W': font_data = font_W; break; case 'X': font_data = font_X; break;
    default: return;
    }
    if (font_data == nullptr) return;
    for (int i = 0; i < FONT_HEIGHT; i++) {
        for (int j = 0; j < FONT_WIDTH; j++) {
            if (font_data[i][j] == 1) PutPixel(StartX + j, StartY + i, Color);
        }
    }
}

void ClearCanvas(int color) {
    for (int i = 0; i < CANVAS_HEIGHT_FONT; i++) {
        for (int j = 0; j < CANVAS_WIDTH_FONT; j++) {
            canvas[i][j] = color;
        }
    }
}

void Render() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);

    // Lấy kích thước của cửa sổ (window)
    int consoleWidth = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    int consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;

    // Kích thước menu
    int menuWidth = CANVAS_WIDTH_FONT;
    int menuHeight = CANVAS_HEIGHT_FONT / 2;

    // Tọa độ menu
    int menuOffsetX = (consoleWidth - menuWidth) / 2;
    int menuOffsetY = (consoleHeight - menuHeight) / 2;
    if (menuOffsetX < 0) menuOffsetX = 0;
    if (menuOffsetY < 0) menuOffsetY = 0;

    for (int i = 0; i < CANVAS_HEIGHT_FONT; i += 2) {
        for (int j = 0; j < CANVAS_WIDTH_FONT; j++) {
            int top_color = canvas[i][j];
            int bot_color = (i + 1 < CANVAS_HEIGHT_FONT) ? canvas[i + 1][j] : 0;

            gotoXY(j + menuOffsetX, (i / 2) + menuOffsetY);

            setColor(top_color, bot_color);
            std::wcout << L"\u2580";
        }
    }

    setColor(0, 15);
}

void DrawString(std::string str, int StartX, int StartY, int Color) {
    int currentX = StartX;
    const int SPACING = 2;
    const int FONT_WIDTH = 4;
    for (char c : str) {
        DrawChar(c, currentX, StartY, Color);
        currentX += (c == ' ') ? (SPACING + 1) : (FONT_WIDTH + SPACING);
    }
}
