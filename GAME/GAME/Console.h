
#ifndef _CONSOLE_H_
#define _CONSOLE_H_

#include "Global.h"

void SetWindowSize(SHORT width, SHORT height);
void SetScreenBufferSize(SHORT width, SHORT height);
void gotoXY(int pX, int pY);
void setColor(int text, int background = 0);
void ClearScreen();
void SetDefaultConsoleColor(int text = 0, int background = 15);
void SetConsoleFont();
void ShowScrollbar(BOOL Show);
#endif
