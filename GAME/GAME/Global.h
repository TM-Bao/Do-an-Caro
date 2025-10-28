#ifndef _GLOBAL_H_
#define _GLOBAL_H_


#include <iostream>
#include <windows.h>
#include <conio.h>
#include <string>
#include <fstream>
#include <io.h>
#include <fcntl.h>
//Xét vị trí bàn cờ
#define LEFT 35
#define TOP 4                         //Vị trí bàn cờ
#define BOARD_SIZE 12


enum Player { EMPTY = 0, X = -1, O = 1 };
enum GameStatus { PLAYING, X_WIN, O_WIN, DRAW };

struct _POINT {
    int x, y; 
    Player c;
};

extern _POINT _A[BOARD_SIZE][BOARD_SIZE];
extern bool _turn;
extern int _x, _y; // Tọa độ con trỏ trên bàn cờ

extern int menuChoice;

#endif
