#include <iostream>
#include <cstring>
#include "game.h"
#include "commandWords.h"

using namespace std;

Game::Game() {
  finished = false;
  Room* outside = new Room("You're outside a cabin");
  Room* hallway = new Room("You're in a hallway");
  Room* exit = new Room("You're at the exit");

  rooms.push_back(outside);
  rooms.push_back(hallway);
  rooms.push_back(exit);

  outside->setExit(1, hallway);
  hallway->setExit(2, outside);
  hallway->setExit(3, exit);
  exit-> setExit(4, hallway);

  Item* key = new Item("key", "A small golden key");
  hallway->addItem(key);

  currentRoom = outside;
}

void Game::play() {
  cout << "Welcome to cabin escape!" << endl;
  currentRoom->getLongDescription();
  while (finished == false) {
    processCommand();
  }
  cout << "Thanks for playing" << endl;
}

void Game::processCommand() {
  char command[20];
  CommandWords commands;
  cout << "What would you like to do?";
  cin >> command;
  if (commands.isCommand(command) == false) {
    cout << "I don't understand that command" << endl;
    commands.showAll();
    return;
  }
  if (strcmp(command, "go") == 0) {
    goRoom();
  }
  else if (strcmp(command, "help") == 0) {
    commands.showAll();
  }
  else if (strcmp(command, "take") == 0) {
    char itemName[20];
    cout << "Take what?";
    cin >> itemName;
    //look for item in the inventory
    for (int i=0; i<inventory.size(); i++) {
      Item* item = currentRoom->getItem(i);
      if (strcmp(inventory[i]->getName(), itemName) == 0) {
        inventory.push_back(item);
        currentRoom->removeItem(item);  
        inventory.erase(inventory.begin() + i);
        cout << "You picked up the " << itemName << endl;
        return;
      }
    }
    cout << "That item is not there" << endl;
  }
  else if (strcmp(command, "drop") == 0) {
    char itemName[20];
    cout << "Drop what?";
    cin >> itemName;
    //look for item in the inventory
    for (int i=0; i<inventory.size(); i++) {
      if (strcmp(inventory[i]->getName(), itemName) == 0) {
        currentRoom->addItem(inventory[i]);
        inventory.erase(inventory.begin() + i);
        cout << "You dropped the " << itemName << endl;
        return;
      }
    }
    cout << "You don't have that item" << endl;
  }
  else if (strcmp(command, "use") == 0) {
    tryEscape();
  }
  else if (strcmp(command, "inventory") == 0) {
    cout << "Your inventory: ";
    if (inventory.size() == 0) {
      cout << "empty";
    }
    for (int i=0; i<inventory.size(); i++) {
      cout << inventory[i]->getName() << " ";
    }
    cout << endl;
  }
  else if (strcmp(command, "quit") == 0) {
    finished = true;
  }
}

void Game::goRoom() {
  char direction[10];
  int directionNum = 0;
  cout << "Which direction (north, east, south, west): ";
  cin >> direction;
  if (strcmp(direction,"north")==0) {
    directionNum = 1;
  } else if (strcmp(direction, "east")==0) {
    directionNum = 2;
  } else if (strcmp(direction, "south")==0) {
    directionNum = 3;
  } else if (strcmp(direction, "west")==0) {
    directionNum = 4;
  } else {
    cout << "That's not a valid direction" << endl;
    return;
  }
  Room* nextRoom = currentRoom->getExit(directionNum);
  if (nextRoom == nullptr) {
    cout << "There's no exit in that direction." << endl;
  } else {
    currentRoom = nextRoom;
    currentRoom->getLongDescription();
  }
}

bool Game::tryEscape() {
  if(currentRoom == rooms[2]) {
    for (int i=0; i<inventory.size(); i++) {
      if (strcmp(inventory[i]->getName(), "key") ==0) {
        cout << "You opened the exit with the key and ecaped!" << endl;
        finished = true;
        return true;
      }
    }
    cout << "The exit is locked. Maybe you need a key..." << endl;
  }
  else {
    cout << "There's nothing to use here" << endl;
  }
  return false;
}
