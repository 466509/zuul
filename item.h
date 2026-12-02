#ifndef ITEM_H
#define ITEM_H

#include <iostream>
#include <cstring>

class Item
{
 private:
  char name[20];
  char description[50];
 public:
  Item(const char* itemName, const char* desc);
  const char* getName();
  const char* getDescription();
};

#endif
