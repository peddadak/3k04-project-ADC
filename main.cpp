#include <iostream>
using namespace std;
#include "Log.h"
#include "LogManager.h"
#include "Dashboard.h"
#include "AlarmController.h"
#include "ADCInputHandler.h"
#include "ADCController.h"
#include "ManualOverride.h"
#include "Login.h"
#include "InputHandler.h"

// Stores a simulated status report for an ADC and passes the same status to the
// Alarm Controller, so the stored status and the alarm state always agree.
void injectStatus(int adcID, int status, int time, int loginID, int cred, LogManager& logManager, AlarmController& alarmController) {
    Log<int> inventoryLog = logManager.generateInventoryLogReport(adcID, loginID, cred);
    int inventory = -1;
    for (int i = inventoryLog.getNumOfEntries() - 1; i >= 0; i--) { // keep the latest real inventory
        if (inventoryLog.getLogEntry(i) != -1) {
            inventory = inventoryLog.getLogEntry(i);
            break;
        }
    }
    logManager.storeLogADC(adcID, status, nullptr, time, inventory); // nullptr = no medicine dispensed
    alarmController.report(adcID, status);
}

int main() {
    // Create instances of the necessary classes
    LogManager logManager;
    Dashboard dashboard;
    AlarmController alarmController;
    ADCInputHandler adcInputHandler;
    ADCController adcController;
    ManualOverride manualOverride;
    Login login;
    InputHandler inputHandler;

    // Example usage of the classes
    int adcID = 0; // Currently selected ADC
    int loginID = 123; // Example login ID
    int credentials = 1; // Example credentials (1 for nurse, 2 for technician and -1 for invalid)
    int time = 1234567890; // Simulated clock, increases with each action


    login.addRegisteredID(loginID, credentials); // Add a registered login ID for testing
    login.addRegisteredID(456, 2); // Add another registered login ID for testing
    adcInputHandler.addADC(); // Add ADC 0 for testing
    adcInputHandler.addADC(); // Add ADC 1 for testing

    // Sample log entries for each ADC
    logManager.storeLogADC(0, 1, "MedicineA", time++, 50);
    logManager.storeLogADC(0, 1, "MedicineB", time++, 30);

    // Register every ADC with the AlarmController and report its last status
    // (one-time system setup before anyone logs in, so it uses technician credentials)
    for (int id = 0; id < adcInputHandler.getNumOfADCs(); id++) {
        alarmController.registerADC(id);
        Log<int> statusLog = logManager.generateStatusLogReport(id, 0, 2);
        if (statusLog.getNumOfEntries() > 0) {
            alarmController.report(id, statusLog.getLogEntry(statusLog.getNumOfEntries() - 1));
        }
    }

    // Outer loop: login screen. Logging out comes back here; 'q' ends the program.
    bool running = true;
    while (running) {
        int cred = login.login(inputHandler, loginID); // Login screen: returns the role and sets loginID
        if (cred == -1) { // input ended before anyone logged in
            break;
        }

        // Menu loop: read the user's choice and run it until they log out or quit
        bool loggedIn = true;
        while (loggedIn) {
            inputHandler.displayMenu(adcID);
            char choice = inputHandler.getMenuChoice();

            // Role access (1 = nurse, 2 = technician)
            if (cred == 1 && (choice == '3' || choice == '4' || choice == '6')) {
                // nurses cannot inject faults/recoveries or use manual override
                cout << "Access denied: Nurses cannot use option " << choice << "." << endl;
                continue;
            }
            if (cred == 2 && (choice == '2' || choice == '7')) {
                // technicians cannot do medicine-related tasks or view patient logs
                cout << "Access denied: Technicians cannot use option " << choice << "." << endl;
                continue;
            }

            switch (choice) {
                case '1':
                case '2':
                    dashboard.generateDashboard(cred, adcID, manualOverride.getADCMode(adcID), alarmController, logManager, choice, loginID, time++, manualOverride.isAlarmOverridden());
                    break;
                case '3':
                    cout << "Simulating fault on ADC " << adcID << endl;
                    injectStatus(adcID, AlarmController::FAULT, time++, loginID, cred, logManager, alarmController);
                    break;
                case '4':
                    cout << "Simulating recovery on ADC " << adcID << endl;
                    injectStatus(adcID, AlarmController::NORMAL, time++, loginID, cred, logManager, alarmController);
                    // Once every fault is cleared, end the silence so a future fault is not silenced
                    if (manualOverride.isAlarmOverridden() && alarmController.getState() == AlarmController::State::Idle) {
                        cout << "All faults cleared: ending alarm silence." << endl;
                        manualOverride.toggleManualOverrideAlarm();
                    }
                    break;
                case '5':
                    adcID = inputHandler.getADCID(adcInputHandler.getNumOfADCs());
                    cout << "Selected ADC " << adcID << endl;
                    break;
                case '6':
                {
                    // Technician-only (enforced above). Silencing only changes the override,
                    // never the AlarmController's flags, so the alarm stays shown (SR-MON-06).
                    bool adcOn = manualOverride.getADCMode(adcID) == ManualOverride::ON;
                    bool silenced = manualOverride.isAlarmOverridden();
                    cout << "--- Manual override (ADC " << adcID << ") ---" << endl;
                    cout << "1 - Turn manual override " << (adcOn ? "OFF" : "ON") << " for this ADC" << endl;
                    cout << "2 - " << (silenced ? "Unsilence" : "Silence") << " the alarm" << endl;
                    cout << "Enter choice: ";
                    char sub = inputHandler.getInput();
                    if (sub == '1') {
                        manualOverride.toggleManualOverrideADC(adcID, adcOn ? ManualOverride::OFF : ManualOverride::ON);
                    }
                    else if (sub == '2') {
                        if (!silenced && alarmController.getState() == AlarmController::State::Idle) {
                            cout << "No active alarm to silence." << endl; // don't allow pre-silencing future alarms
                        }
                        else {
                            manualOverride.toggleManualOverrideAlarm();
                        }
                    }
                    else {
                        cout << "Invalid choice." << endl;
                    }
                    break;
                }
                case '7':
                    cout << "Patient logs: coming soon." << endl;
                    break;
                case 'l':
                    cout << "Logged out." << endl << endl;
                    loggedIn = false; // back to the login screen
                    break;
                case 'q':
                    loggedIn = false;
                    running = false;
                    break;
            }
        }
    }

    cout << "Exiting." << endl;
    return 0;
}
