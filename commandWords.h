#ifndef COMMANDWORDS_H
#define COMMANDWORDS_H

class CommandWords {
 private:
  const char* validCommands[10];
 public:
  CommandWords();
  bool isCommand(const char command[]);
  void showAll();
};

#endif
