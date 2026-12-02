#ifndef ROOM_H
#define ROOM_H

#include <iostream>

class Room {
 private:
  char description[100];
 public:
  Room(const char* desc);
  void setExit();
  void getShortDescription();
  void getExitString();
  void getLongDescription();
  void getExit();
  void addItem();
  void removeItem();
  void getItemString();
};

#endif
