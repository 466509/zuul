#ifndef ROOM_H
#define ROOM_H

#include <iostream>
#include <vector>
#include <map>
#include <cstring>
#include "item.h"

using namespace std;

class Room {
 private:
  char description[100];
  map<int, Room*> exits;
  vector<Item*> items;
 public:
  Room(const char* desc);
  ~Room();

  void setExit(int direction, Room* neighbor);
  const char* getShortDescription();
  void getExitString();
  void getLongDescription();
  Room* getExit(int direction);
  void addItem(Item* item);
  void removeItem(Item* item);
  int getItemCount();
  void getItemString();
  Item* getItem(int position);
};

#endif
