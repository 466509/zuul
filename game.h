#ifndef GAME_H
#define GAME_H

#include <iostream>
#include "room.h"
#include <vector>
#include "commandWords.h"

using namespace std;

class Game {
 private:
  vector<Room*> rooms;
  vector<Item*> inventory;
  vector<Item*> allItems;
  Room* currentRoom;
  bool finished;
  bool doorUnlocked;
  bool windowOpened;

  void processCommand();
  void goRoom();
  bool tryEscape(Item* item);
 public:
  Game();
  ~Game();
  void play();
};

#endif
