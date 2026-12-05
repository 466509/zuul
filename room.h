#ifndef ROOM_H
#define ROOM_H

#include <iostream>
#include <vector>
#include <map>
#include <cstring>
#include "item.h"

using namespace std;

//room class represents a location in the game
class Room {
 private: //info
  char description[200];
  map<int, Room*> exits; //map linking direction numbers to neighboring rooms
  vector<Item*> items; //list of items currently located in this room
 public:
  Room(const char* desc); // constructor
  ~Room(); //destructor

  void setExit(int direction, Room* neighbor); //sets an exit to a neighboring room in a specific direction
  const char* getShortDescription(); //returns a short desc
  void getExitString(); //prints available exits
  void getLongDescription(); //prints full room desc, exits, items
  Room* getExit(int direction); //returns neighboring rooms
  void addItem(Item* item); //adds item to a room
  void removeItem(Item* item); //removes a specific item
  int getItemCount(); //returns num of items in a room
  void getItemString(); //prints all items present in a room
  Item* getItem(int position); //returns a pointer to the item at a specific index
};

#endif
