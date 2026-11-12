#ifndef LOGIN
#define LOGIN
#include "InputHandler.h"
    class Login{
        public:
            // Credential (role) values returned by checkLoginCreds


            Login();
            int checkLoginCreds(int loginID);
            void addRegisteredID(int loginID, int role); // test func assume come preloaded
            int login(InputHandler& input, int& loginID); // login screen: returns the role, sets loginID; -1 at end of input
        private:
            int numOfRegisteredIDs;
            int registeredIDs[100][2];


    };  
#endif 