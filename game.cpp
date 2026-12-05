#include <iostream>
#include <cstring>
#include "game.h"
#include "commandWords.h"

using namespace std;

//constructor
Game::Game() {
  finished = false;
  doorUnlocked = false;
  windowOpened = false;
  
  //creates all rooms with descriptions 
  Room* outside = new Room("being chased by a bear! Get inside the cabin");
  Room* entrance = new Room("inside the cabin entrance");
  Room* hallway = new Room("in a hallway");
  Room* office = new Room("in a messy office");
  Room* attic = new Room("in a dusty attic. The drop outside looks survivabe... If only you could break the window and had a way down...");
  Room* dining = new Room("in the dining room");
  Room* kitchen = new Room("in a messy kitchen");
  Room* living = new Room("in the living room");
  Room* bedroom = new Room("in a bedroom");
  Room* bathroom = new Room("in a dim bathroom");
  Room* stairs = new Room("looking down a flight of rickety stairs");
  Room* basement = new Room("in a very dark basement");
  Room* sunroom = new Room("in a sunny sunroom");
  Room* garden = new Room("in a garden outside");
  Room* strange = new Room("in a strange room");
 
  //store rooms in vector
  rooms.push_back(outside);
  rooms.push_back(entrance);
  rooms.push_back(hallway);
  rooms.push_back(office);
  rooms.push_back(attic);
  rooms.push_back(dining);
  rooms.push_back(kitchen);
  rooms.push_back(living);
  rooms.push_back(bedroom);
  rooms.push_back(bathroom);
  rooms.push_back(stairs);
  rooms.push_back(basement);
  rooms.push_back(sunroom);
  rooms.push_back(garden);
  rooms.push_back(strange);

  //sets up room exits (1:north, 2:east. 3:south, 4:west)
  outside->setExit(2, entrance);
  entrance->setExit(4, outside);
  entrance->setExit(2, hallway);
  entrance->setExit(1, office);
  office->setExit(3, entrance);
  hallway->setExit(3, attic);
  hallway->setExit(2, dining);
  hallway->setExit(4, entrance);
  hallway->setExit(1, strange);
  strange->setExit(3, hallway);
  attic->setExit(1, hallway);
  dining->setExit(4, hallway);
  dining->setExit(2, living);
  dining->setExit(1, kitchen);
  dining->setExit(3, stairs);
  kitchen->setExit(3, dining);
  kitchen->setExit(1, sunroom);
  sunroom->setExit(3, kitchen);
  stairs->setExit(1, dining);
  stairs->setExit(3, basement);
  basement->setExit(1, stairs);
  living->setExit(4, dining);
  living->setExit(1, bedroom);
  living->setExit(3, bathroom);
  living->setExit(2, garden);
  garden->setExit(4, living);
  bedroom->setExit(3, living);
  bathroom->setExit(1, living);

  //creates items
  Item* key = new Item("key", "A small golden key from under the doormat");
  Item* hammer = new Item("hammer", "a hammer");
  Item* rope = new Item("rope", "a strong rope");

  //stores item in vector
  allItems.push_back(key);
  allItems.push_back(hammer);
  allItems.push_back(rope);
 
  //places item in rooms
  outside->addItem(key);
  kitchen->addItem(hammer);
  basement->addItem(rope);
  
  //sets starting location
  currentRoom = outside;
}

//descructor
Game::~Game() {
  for (int i=0; i<rooms.size(); i++) {
    delete rooms[i];
  }
  for (int i=0; i<allItems.size(); i++) {
    delete allItems[i];
  }
}

//main game loop function
void Game::play() {
  cout << "Welcome to cabin escape!" << endl;
  currentRoom->getLongDescription();
  while (finished == false) {
    processCommand();
  }
  cout << "Thanks for playing" << endl;
}

//reads player input commands
void Game::processCommand() {
  char command[20];
  CommandWords commands;
  cout << "What would you like to do? (go, quit, help, take, drop, use, inventory) ";
  cin >> command;

  //validates command
  if (commands.isCommand(command) == false) {
    cout << "I don't understand that command" << endl;
    return;
  }

  //execute
  if (strcmp(command, "go") == 0) {
    goRoom();
  }
  //show all commands for help
  else if (strcmp(command, "help") == 0) {
    commands.showAll();
  }
  //taking items
  else if (strcmp(command, "take") == 0) {
    char itemName[20];
    cout << "Take what? ";
    cin >> itemName;
    bool found = false;

    //look for item in the inventory
    for (int i=0; i<currentRoom->getItemCount(); i++) {
      Item* item = currentRoom->getItem(i);
      if (strcmp(item->getName(), itemName) == 0) {
        inventory.push_back(item); //add item to player's inventory
        currentRoom->removeItem(item);  
        cout << "You picked up the " << itemName << endl;
        found = true;
        break;
      }
    }
    if (found == false) {
      cout << "That item is not there" << endl;
    }
  } 
  //dropping items
  else if (strcmp(command, "drop") == 0) {
    char itemName[20];
    cout << "Drop what? ";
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
  //using items
  else if (strcmp(command, "use") == 0) {
    char itemName[20];
    cout << "What item would you like to use? ";
    cin >> itemName;
    bool found = false;
    for (int i=0; i<inventory.size(); i++) {
      if (strcmp(inventory[i]->getName(), itemName) == 0) {
        found = true;
        if (tryEscape(inventory[i])) {
          return;
        } else {
          cout << "You cannot use that item here" << endl; 
        }
        break;
      }
    }
    if (found == false) {
      cout << "You don't have that item" << endl;
    }
  }
  //prints inventory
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
  //quits game
  else if (strcmp(command, "quit") == 0) {
    finished = true;
  }
}

//handles player movement and checks door lock status
void Game::goRoom() {
  char direction[20];
  int directionNum = 0;
  cout << "Which direction (north, east, south, west): ";
  cin >> direction;
  
  //map direction string to numbers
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
  
  //check if player is trying to go through locked cabin door
  if (currentRoom == rooms[0] && directionNum == 2 && doorUnlocked == false) {
    cout << "The cabin door is locked. You need a key!" << endl;
    return;
  }
  // attempt to go to next room
  Room* nextRoom = currentRoom->getExit(directionNum);
  if (nextRoom == nullptr) {
    cout << "There's no exit in that direction." << endl;
  } else {
    currentRoom = nextRoom;
    currentRoom->getLongDescription();
  }
}

//handles item useage logic and win conditions
bool Game::tryEscape(Item* item) {
  //the user uses the key to unlock the cabin door
  if(strcmp(item->getName(), "key") == 0) {
    if (currentRoom == rooms[0]) {
      doorUnlocked = true;
      cout << "You unlocked the cabin door!" << endl;
      return true;
    }
  //uses a hammer to break the window
  } else if (strcmp(item->getName(),"hammer") ==0) {
    if (currentRoom == rooms[4]) {
      windowOpened = true;
      cout << "You used the hammer to break open the attic window!" << endl;
      return true; 
    }
  //if the attic window is open, escape with the rope
  } else if (strcmp(item->getName(),"rope")==0) {
    if (currentRoom == rooms[4] && windowOpened == true) {
      cout << "You climbed out of the window with the rope!" << endl;
      cout << "You escaped the bear! You win!!" << endl;
      finished = true;
      return true;
    // if the windows not broken, tell player to break it
    } else if (currentRoom == rooms[4]) {
      cout << "You need to break the window first..." << endl;
      return false;
    }
  } 
  return false;
}
