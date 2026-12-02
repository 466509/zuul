#include <iostream>
#include <vector>
#include <cstring>
#include "room.h"
#include "item.h"

using namespace std;

int main () {
  vector<Room*> rooms;
  char command[10];
  while (true) {
    cout << "What do you want to do? (GO, QUIT, TAKE, DROP, USE) ";
    cin >> command;
    if (strcmp(command, "QUIT") == 0) {
      cout << "Thanks for playing!" << endl;
      break;
    }
  }
  return 0;
}
