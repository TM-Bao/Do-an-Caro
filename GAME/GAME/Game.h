#ifndef _GAME_H_
#define _GAME_H_

#include "Global.h"

void startGame();
void runGameLoop();
void saveGame(const std::string& filename);
void loadGameAndPlay(const std::string& filename);

#endif
