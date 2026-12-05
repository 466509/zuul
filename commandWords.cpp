#include <iostream>
#include <cstring>
#include "commandWords.h"

using namespace std;

//constuctor
CommandWords::CommandWords() {
  validCommands[0] = "go";
  validCommands[1] = "quit";
  validCommands[2] = "help";
  validCommands[3] = "take";
  validCommands[4] = "drop";
  validCommands[5] = "use";
  validCommands[6] = "inventory";
}

//checks if the user entered a valid command
bool CommandWords::isCommand(const char command[]) {
  for (int i=0; i<7; i++) {
    if (strcmp(validCommands[i], command) == 0) {
      return true;
    }
  }
  return false;
}

//prints all commands to the user for help
void CommandWords::showAll() {
  for (int i=0; i<7; i++) {
    cout << "type one of the following: " << validCommands[i] << " ";
  }
  cout << endl;
}
