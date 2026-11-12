#include "Login.h"
#include <iostream>
using namespace std;
Login :: Login() {
     numOfRegisteredIDs = 0;
}

int Login::checkLoginCreds(int loginID){
     for (int i = 0; i < numOfRegisteredIDs; i++){
          if (registeredIDs[i][0] == loginID){
               return registeredIDs[i][1]; // Return the role
          }
     }
     return -1; // Return -1 if login ID is not found
}

int Login::login(InputHandler& input, int& loginID){
     cout << "===== ADC System Login =====" << endl;
     while (true) {
          int id = input.getLoginID();
          if (id == -1) { // end of input, no one can log in
               return -1;
          }
          int role = checkLoginCreds(id);
          if (role == 1) {
               cout << "Logged in as Nurse" << endl;
               loginID = id;
               return 1;
          }
          else if (role == 2) {
               cout << "Logged in as Technician" << endl;
               loginID = id;
               return 2;
          }
          else { // not registered (or unknown role), ask again
               cout << "Login ID not registered. Try again." << endl;
          }
     }
}




void Login::addRegisteredID(int loginID, int role){
     for (int i = 0; i < numOfRegisteredIDs; i++){
          if(registeredIDs[i][0] == loginID){
               cout << "Login ID already registered." << endl;
               return;
          }
     }
     if (numOfRegisteredIDs < 100){
          registeredIDs[numOfRegisteredIDs][0] = loginID;
          registeredIDs[numOfRegisteredIDs][1] = role;
          numOfRegisteredIDs++;
     }
     else{
           cout << "Maximum number of registered IDs reached." << endl;
     }
     
}


    


