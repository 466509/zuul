#ifndef GAME_H
#define GAME_H

#include <iostream>
#include "room.h"
#include <vector>
#include "commandWords.h"

using namespace std;

//game class contains the main game loop, inventory, rooms, and win logic
class Game {
 private:
  vector<Room*> rooms; //collection of all rooms in the game
  vector<Item*> inventory; //player's carried items
  vector<Item*> allItems; //collection of all items
  Room* currentRoom; //pointer to the room the player is currently in
  bool finished; //tracks whether the game has ended
  bool doorUnlocked; //tracks if the cabin entrance door is unlocked
  bool windowOpened; //tracks if the attic window is broken open

  void processCommand(); //processes user input commands
  void goRoom(); //handles player movement between rooms
  bool tryEscape(Item* item); //handles logic when using items
 public:
  Game(); //constructor
  ~Game(); //desctructor
  void play(); //starts the main game loop
};

#endif
