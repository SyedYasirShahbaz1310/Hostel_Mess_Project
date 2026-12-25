#include <iostream>
#include <fstream>
#include <iomanip>
#include "logic.h"
#include "files.h"
using namespace std;

// --- 1. SAFE INPUT FUNCTIONS ---

int safeInt(string msg, int minV, int maxV) {
    int num;
    while (true) {
        cout << msg;
        cin >> num;

        if (cin.fail() || num < minV || num > maxV) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Enter a number from " << minV << " to " << maxV << "." << endl;
        } else {
            cin.ignore(1000, '\n');
            return num;
        }
    }
}

double safeDouble(string msg, double minV, double maxV) {
    double num;
    while (true) {
        cout << msg;
        cin >> num;

        if (cin.fail() || num < minV || num > maxV) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid amount! Enter a value from " << minV << " to " << maxV << "." << endl;
        } else {
            cin.ignore(1000, '\n');
            return num;
        }
    }
}

string safeText(string msg) {
    string text;
    while (true) {
        cout << msg;
        getline(cin, text);

        if (text == "") {
            cout << "This cannot be left empty!" << endl;
            continue;
        }

        // Replace commas with spaces so the CSV format remains valid
        for (int i = 0; i < (int)text.length(); i++) {
            if (text[i] == ',') {
                text[i] = ' ';
            }
        }
        return text;
    }
}

// --- 2. CORE FORMULAS (FOR UNIT TESTS) ---

int findStudent(Student list[], int count, int rollNo) {
    for (int i = 0; i < count; i++) {
        if (list[i].rollNo == rollNo) {
            return i;
        }
    }
    return -1;
}

double calcBill(Student s, Config cfg) {
    // 1. Handle partial-month joining
    int activeDays = cfg.totalDays - s.joinDay + 1;
    if (activeDays < 0) activeDays = 0;

    // 2. Subtract official holidays (rebate overlapping holidays edge case)
    int billableDays = activeDays - cfg.holidays;
    if (billableDays < 0) billableDays = 0;

    // 3. Leave days can never exceed billable days
    int validLeaves = s.leaveDays;
    if (validLeaves > billableDays) {
        validLeaves = billableDays;
    }

    double baseBill = billableDays * cfg.dailyRate;
    double rebate = validLeaves * cfg.rebatePerDay;

    // The bill will never be negative
    if (rebate > baseBill) {
        rebate = baseBill;
    }

    double guestCost = s.guestMeals * cfg.guestRate;
    double lateCost = 0.0;
    if (s.isLate == 1) {
        lateCost = cfg.lateFee;
    }

    return (baseBill - rebate) + guestCost + lateCost;
}

double calcWastePercent(int cooked, int eaten) {
    if (cooked <= 0) return 0.0;
    int wasted = cooked - eaten;
    if (wasted < 0) wasted = 0;
    return (wasted * 100.0) / cooked;
}

// --- 3. MENU OPERATIONS ---

void addStudent(Student list[], int &count, Config cfg) {
    if (count >= MAX_STUDENTS) {
        cout << "The hostel mess is full!" << endl;
        return;
    }

    int roll = safeInt("Enter Roll No (1 - 99999): ", 1, 99999);
    if (findStudent(list, count, roll) != -1) {
        cout << "This Roll No is already registered!" << endl;
        return;
    }

    Student s;
    s.rollNo = roll;
    s.name = safeText("Student Name: ");
    s.room = safeText("Room No (e.g. A-101): ");
    s.joinDay = safeInt("Joining Day (1 - " + to_string(cfg.totalDays) + "): ", 1, cfg.totalDays);
    s.meals = 0;
    s.guestMeals = 0;
    s.leaveDays = 0;
    s.isLate = 0;

    list[count] = s;
    count++;

    writeAudit("New Student Registered: RollNo=" + to_string(s.rollNo) + " Name=" + s.name);
    cout << "Student registered successfully!" << endl;
}

void addDailyMeal(Student list[], int count) {
    int roll = safeInt("Student Roll No: ", 1, 99999);
    int idx = findStudent(list, count, roll);
    if (idx == -1) {
        cout << "Student not found!" << endl;
        return;
    }

    int meals = safeInt("How many meals were eaten today (0 - 3): ", 0, 3);
    int guests = safeInt("How many guest meals (0 - 10): ", 0, 10);

    list[idx].meals = list[idx].meals + meals;
    list[idx].guestMeals = list[idx].guestMeals + guests;

    cout << "Attendance record updated for " << list[idx].name << "!" << endl;
}

void addLeave(Student list[], int count, Config cfg) {
    int roll = safeInt("Student Roll No: ", 1, 99999);
    int idx = findStudent(list, count, roll);
    if (idx == -1) {
        cout << "Student not found!" << endl;
        return;
    }

    int activeDays = cfg.totalDays - list[idx].joinDay + 1;
    int billable = activeDays - cfg.holidays;
    int maxAllowed = billable - list[idx].leaveDays;

    if (maxAllowed <= 0) {
        cout << "No additional leaves can be applied to this student!" << endl;
        return;
    }

    int days = safeInt("How many leave days should be added (1 - " + to_string(maxAllowed) + "): ", 1, maxAllowed);
    list[idx].leaveDays = list[idx].leaveDays + days;

    writeAudit("Leave Rebate Added: RollNo=" + to_string(roll) + " Days=" + to_string(days));
    cout << "Rebate applied! Total leaves: " << list[idx].leaveDays << endl;
}

void setLateFee(Student list[], int count) {
    int roll = safeInt("Student Roll No: ", 1, 99999);
    int idx = findStudent(list, count, roll);
    if (idx == -1) {
        cout << "Student not found!" << endl;
        return;
    }

    int opt = safeInt("Apply late fee? (1 = Yes, 0 = No): ", 0, 1);
    list[idx].isLate = opt;

    writeAudit("Late Fee Changed: RollNo=" + to_string(roll) + " Status=" + to_string(opt));
    cout << "Late fee status updated!" << endl;
}

// Student Privacy Portal: A student can only view their own bill
void viewMyBill(Student list[], int count, Config cfg) {
    int roll = safeInt("Enter your Roll No: ", 1, 99999);
    int idx = findStudent(list, count, roll);
    if (idx == -1) {
        cout << "Your Roll No was not found in the records." << endl;
        return;
    }

    Student s = list[idx];
    double bill = calcBill(s, cfg);

    cout << fixed << setprecision(2);
    cout << "\n--- YOUR PERSONAL MESS BILL ---" << endl;
    cout << "Name       : " << s.name << endl;
    cout << "Room       : " << s.room << endl;
    cout << "Join Day   : " << s.joinDay << endl;
    cout << "Meals      : " << s.meals << endl;
    cout << "Guest Meals: " << s.guestMeals << endl;
    cout << "Leave Days : " << s.leaveDays << " (Official Holidays: " << cfg.holidays << ")" << endl;
    cout << "Late Fee   : " << (s.isLate == 1 ? cfg.lateFee : 0.0) << " PKR" << endl;
    cout << "-------------------------------" << endl;
    cout << "TOTAL BILL : " << bill << " PKR" << endl;
}

void addDailyMenu(DailyMenu logs[], int &logCount, Config cfg) {
    if (logCount >= MAX_DAYS) {
        cout << "All 31 logs for this month have been used!" << endl;
        return;
    }

    DailyMenu m;
    m.day = safeInt("Day of Month (1 - " + to_string(cfg.totalDays) + "): ", 1, cfg.totalDays);
    m.menuName = safeText("Today's Menu (e.g. Lentils and Rice): ");
    m.cooked = safeInt("How many plates were cooked (1 - 1000): ", 1, 1000);
    m.eaten = safeInt("How many plates were eaten (0 - " + to_string(m.cooked) + "): ", 0, m.cooked);

    logs[logCount] = m;
    logCount++;

    double pct = calcWastePercent(m.cooked, m.eaten);
    cout << fixed << setprecision(1);
    cout << "Menu and wastage saved! Today's waste: " << pct << "%" << endl;
}

void changeRates(Config &cfg) {
    cout << "\n--- Current Rates ---" << endl;
    cout << "Daily Rate: " << cfg.dailyRate
         << " | Guest: " << cfg.guestRate
         << " | Rebate: " << cfg.rebatePerDay
         << " | Late Fee: " << cfg.lateFee
         << " | Holidays: " << cfg.holidays << endl;

    cfg.dailyRate = safeDouble("New Daily Rate: ", 50, 5000);
    cfg.guestRate = safeDouble("New Guest Rate: ", 50, 3000);
    cfg.rebatePerDay = safeDouble("New Rebate/Day: ", 0, cfg.dailyRate);
    cfg.lateFee = safeDouble("New Late Fee: ", 0, 5000);
    cfg.holidays = safeInt("Official Holidays This Month (0 - 15): ", 0, 15);

    saveConfig(cfg);
    writeAudit("Mess Rates Updated by Warden.");
    cout << "New rates have been saved in config.txt!" << endl;
}

void showAuditLog() {
    ifstream file("audit_log.txt");
    if (!file.is_open()) {
        cout << "No audit log has been created yet." << endl;
        return;
    }

    cout << "\n--- WARDEN AUDIT LOG ---" << endl;
    string line;
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

void makeMonthlyBills(Student list[], int count, Config cfg) {
    if (count == 0) {
        cout << "No students are registered!" << endl;
        return;
    }

    // 1. CSV file for the Accounts Office (Excel compatible)
    ofstream csv("monthly_bills.csv");
    csv << "RollNo,Name,Room,JoinDay,MealsAttended,LeaveDays,GuestMeals,LateFee,TotalBill_PKR" << endl;

    // 2. Attendance and bill summary report for the Warden
    ofstream txt("monthly_report.txt");
    txt << "========== MONTHLY BILL & ATTENDANCE REPORT ==========" << endl;
    txt << left << setw(8) << "RollNo" << setw(18) << "Name"
        << setw(8) << "Meals" << setw(8) << "Leave"
        << setw(8) << "Guest" << setw(12) << "Bill(PKR)" << endl;
    txt << "------------------------------------------------------" << endl;

    cout << "\n========== MONTHLY BILLS & ATTENDANCE ==========" << endl;
    cout << left << setw(8) << "RollNo" << setw(18) << "Name"
         << setw(8) << "Meals" << setw(8) << "Leave"
         << setw(8) << "Guest" << setw(12) << "Bill(PKR)" << endl;
    cout << "------------------------------------------------------" << endl;

    double grandTotal = 0.0;
    int totalMeals = 0;

    cout << fixed << setprecision(2);
    txt << fixed << setprecision(2);
    csv << fixed << setprecision(2);

    for (int i = 0; i < count; i++) {
        double bill = calcBill(list[i], cfg);
        grandTotal = grandTotal + bill;
        totalMeals = totalMeals + list[i].meals;

        cout << left << setw(8) << list[i].rollNo
             << setw(18) << list[i].name
             << setw(8) << list[i].meals
             << setw(8) << list[i].leaveDays
             << setw(8) << list[i].guestMeals
             << setw(12) << bill << endl;

        txt << left << setw(8) << list[i].rollNo
            << setw(18) << list[i].name
            << setw(8) << list[i].meals
            << setw(8) << list[i].leaveDays
            << setw(8) << list[i].guestMeals
            << setw(12) << bill << endl;

        csv << list[i].rollNo << ","
            << list[i].name << ","
            << list[i].room << ","
            << list[i].joinDay << ","
            << list[i].meals << ","
            << list[i].leaveDays << ","
            << list[i].guestMeals << ","
            << (list[i].isLate == 1 ? cfg.lateFee : 0.0) << ","
            << bill << endl;
    }

    cout << "------------------------------------------------------" << endl;
    cout << "Total Students: " << count << " | Total Meals: " << totalMeals << " | Grand Total: PKR " << grandTotal << endl;

    txt << "------------------------------------------------------" << endl;
    txt << "Total Students: " << count << " | Total Meals: " << totalMeals << " | Grand Total: PKR " << grandTotal << endl;

    csv.close();
    txt.close();
    cout << "[Saved] 'monthly_bills.csv' and 'monthly_report.txt' have been created!" << endl;
}

void makeWastageReport(DailyMenu logs[], int logCount) {
    if (logCount == 0) {
        cout << "No daily menu or wastage data has been entered yet!" << endl;
        return;
    }

    ofstream txt("wastage_report.txt");
    txt << "========== FOOD WASTAGE REPORT ==========" << endl;

    cout << "\n========== FOOD WASTAGE REPORT ==========" << endl;
    cout << left << setw(6) << "Day" << setw(20) << "Menu"
         << setw(10) << "Cooked" << setw(10) << "Eaten" << setw(10) << "Waste%" << endl;
    cout << "--------------------------------------------------------" << endl;

    int totalCooked = 0;
    int totalEaten = 0;
    cout << fixed << setprecision(1);
    txt << fixed << setprecision(1);

    for (int i = 0; i < logCount; i++) {
        double pct = calcWastePercent(logs[i].cooked, logs[i].eaten);
        totalCooked = totalCooked + logs[i].cooked;
        totalEaten = totalEaten + logs[i].eaten;

        cout << left << setw(6) << logs[i].day
             << setw(20) << logs[i].menuName
             << setw(10) << logs[i].cooked
             << setw(10) << logs[i].eaten
             << pct << "%" << endl;

        txt << "Day " << logs[i].day << " | " << logs[i].menuName
            << " | Cooked: " << logs[i].cooked
            << " | Eaten: " << logs[i].eaten
            << " | Waste: " << pct << "%" << endl;
    }

    double overall = calcWastePercent(totalCooked, totalEaten);
    cout << "--------------------------------------------------------" << endl;
    cout << "Overall Wastage: " << overall << "% (" << (totalCooked - totalEaten) << " plates wasted)" << endl;
    txt << "Overall Wastage: " << overall << "%" << endl;

    txt.close();
    cout << "[Saved] 'wastage_report.txt' has been created!" << endl;
}