#ifndef INPUTHANDLER
#define INPUTHANDLER
// Module: Input Handler
// Secret: how user input is read and validated.
class InputHandler
{
    public:
        char getInput();
        void displayMenu(int adcID);      // prints the user's choices
        char getMenuChoice();             // returns '1'-'7', 'l' or 'q', re-prompts on invalid input
        int getLoginID();       
        int getADCID(int numOfADCs);      // returns a valid ADC ID (0 to numOfADCs - 1)
    private:
        char input;


};


#endif
