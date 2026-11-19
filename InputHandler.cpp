#include "InputHandler.h"
#include <iostream>
#include <string>
using namespace std;
     char InputHandler::getInput() {
      string line;
      if (!getline(cin, line)) { // end of input, treat as quit
          input = 'q';
          return input;
      }
      if (line.length() != 1) { // only single characters are valid choices
          input = ' ';
          return input;
      }
      input = line[0];
      return input;
  };
    int InputHandler::getLoginID(){
        while (true) {
            cout << "Please enter Login ID: ";
            string line;
            if (!getline(cin, line)) { // end of input, no login possible
                return -1;
            }
            try {
                size_t used;
                int id = stoi(line, &used);
                if (used == line.length() && id >= 0) { // whole line must be a non-negative number
                    return id;
                }
            } catch (...) {
                // not a number, fall through to the error message
            }
            cout << "Login ID must be a non-negative number." << endl;
        }
    };


     void InputHandler::displayMenu(int adcID) {
      cout << endl << "====== ADC Menu (selected ADC: " << adcID << ") ======" << endl;
      cout << "1 - Display selected ADC information" << endl;
      cout << "2 - Display medicine history" << endl;
      cout << "3 - Inject a simulated fault" << endl;
      cout << "4 - Inject a simulated recovery" << endl;
      cout << "5 - Select another registered ADC" << endl;
      cout << "6 - Manual override (Technician only)" << endl;
      cout << "7 - Patient logs (Nurse only)" << endl;
      cout << "l - Log out" << endl;
      cout << "q - Exit" << endl;
      cout << "Enter choice: ";
  };

     char InputHandler::getMenuChoice() {
      while (true) {
          char choice = getInput();
          if ((choice >= '1' && choice <= '7') || choice == 'l' || choice == 'q') {
              return choice;
          }
          cout << "Invalid choice. Please enter 1-7, l or q: ";
      }
  };

     int InputHandler::getADCID(int numOfADCs) {
      while (true) {
          cout << "Enter ADC ID (0 to " << numOfADCs - 1 << "): ";
          string line;
          if (!getline(cin, line)) { // end of input, keep the first ADC
              return 0;
          }
          try {
              size_t used;
              int id = stoi(line, &used);
              if (used == line.length() && id >= 0 && id < numOfADCs) {
                  return id;
              }
          } catch (...) {
              // not a number, fall through to the error message
          }
          cout << "Invalid ADC ID." << endl;
      }
  };
