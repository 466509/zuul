#ifndef GAME_H
#define GAME_H

#include <iostream>
#include "room.h"

using namespace std;

class Game {
  vector<Room*> rooms;
  void play();
  void processCommand();
  void goRoom();
  sbool tryEscape();
};

#endif
