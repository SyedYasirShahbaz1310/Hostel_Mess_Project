#include <iostream>
#include "data.h"
#include "files.h"
#include "logic.h"
using namespace std;

int main() {
    Config cfg = loadConfig();
    Student students[MAX_STUDENTS];
    DailyMenu logs[MAX_DAYS];

    int studentCount = loadStudents(students);
    int logCount = loadMenus(logs);

    cout << "===========================================" << endl;
    cout << "   HOSTEL MESS MANAGEMENT SYSTEM (PF CCP)  " << endl;
    cout << "===========================================" << endl;
    cout << "Loaded: " << studentCount << " students, " << logCount << " menu logs." << endl;

    int role;
    do {
        cout << "\n--- SELECT MODE ---" << endl;
        cout << "1. Staff / Warden Portal (Demo PIN: 1234)" << endl;
        cout << "2. Student Portal (View Only Your Bill)" << endl;
        cout << "0. Save & Exit" << endl;

        role = safeInt("Choose an option (0 - 2): ", 0, 2);

        if (role == 2) {
            viewMyBill(students, studentCount, cfg);
        }
        else if (role == 1) {
            int pin = safeInt("Enter Staff PIN (1234): ", 0, 9999);
            if (pin != 1234) {
                cout << "Incorrect PIN! Access denied." << endl;
                continue;
            }

            int ch;
            do {
                cout << "\n----------- STAFF / WARDEN MENU -----------" << endl;
                cout << "1. Register New Student" << endl;
                cout << "2. Record Daily Meals & Guest Meals" << endl;
                cout << "3. Apply Leave / Rebate" << endl;
                cout << "4. Set / Remove Late Fee" << endl;
                cout << "5. Record Daily Menu & Food Wastage" << endl;
                cout << "6. Generate Monthly Bills & Attendance (CSV/TXT)" << endl;
                cout << "7. Generate Food Wastage Report" << endl;
                cout << "8. Update Mess Rates & Holidays (config.txt)" << endl;
                cout << "9. View Warden Audit Log" << endl;
                cout << "0. Back to Mode Selection" << endl;
                cout << "-------------------------------------------" << endl;

                ch = safeInt("Option (0 - 9): ", 0, 9);

                if (ch == 1) {
                    addStudent(students, studentCount, cfg);
                    saveStudents(students, studentCount);
                } else if (ch == 2) {
                    addDailyMeal(students, studentCount);
                    saveStudents(students, studentCount);
                } else if (ch == 3) {
                    addLeave(students, studentCount, cfg);
                    saveStudents(students, studentCount);
                } else if (ch == 4) {
                    setLateFee(students, studentCount);
                    saveStudents(students, studentCount);
                } else if (ch == 5) {
                    addDailyMenu(logs, logCount, cfg);
                    saveMenus(logs, logCount);
                } else if (ch == 6) {
                    makeMonthlyBills(students, studentCount, cfg);
                } else if (ch == 7) {
                    makeWastageReport(logs, logCount);
                } else if (ch == 8) {
                    changeRates(cfg);
                } else if (ch == 9) {
                    showAuditLog();
                }

            } while (ch != 0);
        }

    } while (role != 0);

    saveStudents(students, studentCount);
    saveMenus(logs, logCount);
    saveConfig(cfg);
    cout << "All data has been saved with backup (.bak) files. Goodbye!" << endl;
    return 0;
}