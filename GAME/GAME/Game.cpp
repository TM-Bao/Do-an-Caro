#include "Game.h"
#include "View.h"
#include "Console.h"


_POINT _A[BOARD_SIZE][BOARD_SIZE];
bool _turn;
int _x, _y;


void resetData() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            _A[i][j].x = 6 * j + LEFT + 3; 
            _A[i][j].y = 3 * i + TOP + 1;
            _A[i][j].c = EMPTY;
        }
    }
    _turn = true;
    int mid = BOARD_SIZE / 2;
    _x = _A[mid][mid].x;
    _y = _A[mid][mid].y;
}

bool isFull() {
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            if (_A[i][j].c == EMPTY) return false;
    return true;
}

Player checkBoard(int pX, int pY) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (_A[i][j].x == pX && _A[i][j].y == pY && _A[i][j].c == EMPTY) {
                _A[i][j].c = (_turn ? X : O);
                PrintCell(i, j, _A[i][j].c);
                return _A[i][j].c;
            }
        }
    }
    return EMPTY;
}

GameStatus testBoard() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            Player c = _A[i][j].c;
            if (c == EMPTY) continue;
            if (j + 4 < BOARD_SIZE && c == _A[i][j + 1].c && c == _A[i][j + 2].c && c == _A[i][j + 3].c && c == _A[i][j + 4].c) return (c == X) ? X_WIN : O_WIN;
            if (i + 4 < BOARD_SIZE && c == _A[i + 1][j].c && c == _A[i + 2][j].c && c == _A[i + 3][j].c && c == _A[i + 4][j].c) return (c == X) ? X_WIN : O_WIN;
            if (i + 4 < BOARD_SIZE && j + 4 < BOARD_SIZE && c == _A[i + 1][j + 1].c && c == _A[i + 2][j + 2].c && c == _A[i + 3][j + 3].c && c == _A[i + 4][j + 4].c) return (c == X) ? X_WIN : O_WIN;
            if (i + 4 < BOARD_SIZE && j >= 4 && c == _A[i + 1][j - 1].c && c == _A[i + 2][j - 2].c && c == _A[i + 3][j - 3].c && c == _A[i + 4][j - 4].c) return (c == X) ? X_WIN : O_WIN;
        }
    }
    return isFull() ? DRAW : PLAYING;
}

void moveUp() { if (_y > _A[0][0].y) { _y -= 3; gotoXY(_x, _y); } } 
void moveDown() { if (_y < _A[BOARD_SIZE - 1][BOARD_SIZE - 1].y) { _y += 3; gotoXY(_x, _y); } } 
void moveLeft() { if (_x > _A[0][0].x) { _x -= 6; gotoXY(_x, _y); } } 
void moveRight() { if (_x < _A[BOARD_SIZE - 1][BOARD_SIZE - 1].x) { _x += 6; gotoXY(_x, _y); } } 


void startGame() {
    DrawChessBoard(BOARD_SIZE);
    resetData();
    DrawPlayerInfo(_turn);
    gotoXY(_x, _y);
}

void runGameLoop() {
    while (true) {
        gotoXY(_x, _y);
        int key = toupper(_getch());
        if (key == 27) return; // Quay về menu khi nhấy ESC

        switch (key) {
        case 'W': moveUp(); break;
        case 'S': moveDown(); break;
        case 'A': moveLeft(); break;
        case 'D': moveRight(); break;
        case 'L': saveGame("save.txt"); break;
        case 13: // ENTER
            if (checkBoard(_x, _y) != EMPTY) {
                GameStatus result = testBoard();
                if (result != PLAYING) {
                    ShowWinner(result == X_WIN ? X : (result == O_WIN ? O : EMPTY));
                    if (toupper(_getch()) == 'Y') {
                        startGame();
                    }
                    else {
                        return;
                    }
                }
                else {
                    _turn = !_turn;
                    DrawPlayerInfo(_turn);
                }
            }
            break;
        }
    }
}

void saveGame(const std::string& filename) {
    std::ofstream f(filename);
    if (!f.is_open()) return;
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) f << (int)_A[i][j].c << " ";
        f << "\n";
    }
    f << _turn;
    f.close();
}

void loadGameAndPlay(const std::string& filename) {
    std::ifstream f(filename);
    if (!f.is_open()) {
        ClearScreen();
        gotoXY(LEFT, TOP);
        std::cout << "Save file not found! Press any key to return...";
        _getch();
        return;
    }
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            int val; f >> val;
            _A[i][j].c = (Player)val;
        }
    }
    f >> _turn;
    f.close();

    DrawChessBoard(BOARD_SIZE);
    for (int i = 0; i < BOARD_SIZE; i++)
        for (int j = 0; j < BOARD_SIZE; j++)
            PrintCell(i, j, _A[i][j].c);
    DrawPlayerInfo(_turn);
    gotoXY(_x, _y);

//Load game khi kết thúc ván
    runGameLoop();
}