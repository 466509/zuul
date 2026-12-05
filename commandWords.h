#ifndef COMMANDWORDS_H
#define COMMANDWORDS_H

// command words class to manage the list of all valid commands
class CommandWords {
 private:
  const char* validCommands[10]; //array storing allowed commands
 public:
  CommandWords(); //constructor
  bool isCommand(const char command[]); //checks if a given input matches a valid command
  void showAll(); //prints all commands
};

#endif
