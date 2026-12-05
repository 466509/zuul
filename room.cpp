#include "room.h"
using namespace std;

Room::Room(const char* desc) {
  strcpy(description, desc);
}

Room::~Room() {
  items.clear();
}

void Room::setExit(int direction, Room* neighbor) {
  exits[direction]=neighbor;
}

const char* Room::getShortDescription() {
  return description;
}

void Room::getExitString() {
  cout << "Exits: ";
  if (exits.find(1)!=exits.end()){
    cout << "NORTH ";
  }
  if (exits.find(2)!=exits.end()){ 
    cout << "EAST ";  
  }
  if (exits.find(3)!=exits.end()){ 
    cout << "SOUTH ";  
  }
  if (exits.find(4)!=exits.end()){ 
    cout << "WEST ";  
  }
  cout << endl;
}

void Room::getLongDescription() {
  cout << endl;
  cout << "You are " << description << "." << endl;
  getExitString();
  getItemString();
}

Room* Room::getExit(int direction) {
  if (exits.find(direction) != exits.end()) {
    return exits[direction];
  }
  return nullptr;
}

void Room::addItem(Item* item) {
  items.push_back(item);
}

void Room::removeItem(Item* item){
  for (int i=0; i<items.size(); i++) {
    if (items[i]==item) {
      items.erase(items.begin() + i);
      return;
    }
  }
}

void Room::getItemString() {
  if (items.size() ==0) {
    cout << "There are no items in the room." << endl;
  } else {
    cout<< "Items here: ";
    for (int i=0; i<items.size(); i++) {
      cout << items[i]->getName() << " ";
    }
    cout << endl;
  }
}

int Room::getItemCount() {
  return items.size();
}

Item* Room::getItem(int position) {
  if (position >= 0 && position < items.size()) {
    return items[position];
  }
  return nullptr;
}
