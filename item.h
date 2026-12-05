#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <cstring>

//Item class that represents items that can be picked up, dropped, and used
class Item
{
 private: //info
  char name[20];
  char description[50];
 public:
  //constructor for name and desc
  Item(const char* itemName, const char* desc);
  const char* getName(); //getter for item's name
  const char* getDescription();  //getter for item's desc
};

#endif
