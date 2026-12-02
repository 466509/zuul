#include "item.h"

Item::Item(const char* itemName, const char* desc) {
  strcpy(name, itemName);
  strcpy(description, desc);
}

const char* Item::getName() {
  return name;
}

const char* Item::getDescription() {
  return description;
}
