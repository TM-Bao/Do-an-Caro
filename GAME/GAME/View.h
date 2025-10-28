#ifndef _VIEW_H_
#define _VIEW_H_

#include "Global.h"

void DrawChessBoard(int size);
void PrintCell(int i, int j, Player player);
void DrawPlayerInfo(bool turn);
void ShowWinner(int winner);

#endif
