#include "item.h"

//constructor
Item::Item(const char* itemName, const char* desc) {
  strcpy(name, itemName);
  strcpy(description, desc);
}

//returns items name
const char* Item::getName() {
  return name;
}

//returns items description
const char* Item::getDescription() {
  return description;
}
