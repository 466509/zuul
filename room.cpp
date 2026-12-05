#include "room.h"
using namespace std;

//constructor that initializes room desc
Room::Room(const char* desc) {
  strcpy(description, desc);
}

//destructor
Room::~Room() {
  items.clear();
}

//sets up exits for a given direction and neighbor
void Room::setExit(int direction, Room* neighbor) {
  exits[direction]=neighbor;
}

//returns the room's text desc
const char* Room::getShortDescription() {
  return description;
}

//outputs all available exit directions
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

//prints desc of room, exits, and items in that room
void Room::getLongDescription() {
  cout << endl;
  cout << "You are " << description << "." << endl;
  getExitString();
  getItemString();
}

//returns pointer to the neighboring room in a specified direction or nullptr if none
Room* Room::getExit(int direction) {
  if (exits.find(direction) != exits.end()) {
    return exits[direction];
  }
  return nullptr;
}

//Adds a specified item
void Room::addItem(Item* item) {
  items.push_back(item);
}

//removes a specified item
void Room::removeItem(Item* item){
  for (int i=0; i<items.size(); i++) {
    if (items[i]==item) {
      items.erase(items.begin() + i);
      return;
    }
  }
}

//prints all items in a room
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

//returns the total num of items in a room
int Room::getItemCount() {
  return items.size();
}

//returns a pointer to the item at a specified index
Item* Room::getItem(int position) {
  if (position >= 0 && position < items.size()) {
    return items[position];
  }
  return nullptr;
}
