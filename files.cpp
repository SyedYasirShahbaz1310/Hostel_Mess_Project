#include <iostream>
#include <fstream>
#include "files.h"
using namespace std;

// Creates a .bak copy of the existing file before every save
void makeBackup(string filename) {
    ifstream oldFile(filename);
    if (!oldFile.is_open()) {
        return; // Skip the backup if the file does not exist yet
    }

    ofstream bakFile(filename + ".bak");
    string line;
    while (getline(oldFile, line)) {
        bakFile << line << endl;
    }

    oldFile.close();
    bakFile.close();
}

// Records every change for the warden's audit log
void writeAudit(string message) {
    ofstream file("audit_log.txt", ios::app);
    if (file.is_open()) {
        file << "[AUDIT] " << message << endl;
        file.close();
    }
}

// Loads rates from config.txt
Config loadConfig() {
    Config cfg = {350.0, 200.0, 300.0, 500.0, 30, 2};
    ifstream file("config.txt");

    if (!file.is_open()) {
        saveConfig(cfg); // Creates the file automatically on the first run
        return cfg;
    }

    string key;
    double val;
    while (file >> key >> val) {
        if (key == "dailyRate") cfg.dailyRate = val;
        else if (key == "guestRate") cfg.guestRate = val;
        else if (key == "rebatePerDay") cfg.rebatePerDay = val;
        else if (key == "lateFee") cfg.lateFee = val;
        else if (key == "totalDays") cfg.totalDays = (int)val;
        else if (key == "holidays") cfg.holidays = (int)val;
    }

    file.close();
    return cfg;
}

void saveConfig(Config cfg) {
    makeBackup("config.txt");
    ofstream file("config.txt");
    if (!file.is_open()) {
        cout << "Error: config.txt could not be saved!" << endl;
        return;
    }

    file << "dailyRate " << cfg.dailyRate << endl;
    file << "guestRate " << cfg.guestRate << endl;
    file << "rebatePerDay " << cfg.rebatePerDay << endl;
    file << "lateFee " << cfg.lateFee << endl;
    file << "totalDays " << cfg.totalDays << endl;
    file << "holidays " << cfg.holidays << endl;
    file.close();
}

// Loads students.csv (corrupted lines will not cause a crash)
int loadStudents(Student list[]) {
    ifstream file("students.csv");
    if (!file.is_open()) {
        return 0;
    }

    string line;
    getline(file, line); // Skip the first header line

    int count = 0;
    while (count < MAX_STUDENTS) {
        Student s;
        char c1, c2, c3, c4, c5, c6;

        // Read the Roll No first
        if (!(file >> s.rollNo)) {
            if (file.eof()) break; // Reached the end of the file
            file.clear();          // Clear the error
            getline(file, line);   // Skip the corrupted line
            cout << "[Warning] Corrupted student line skipped." << endl;
            continue;
        }

        // Read the remaining numbers and commas
        if (!(file >> c1 >> s.joinDay >> c2 >> s.meals >> c3 >> s.guestMeals >> c4 >> s.leaveDays >> c5 >> s.isLate >> c6)
            || c1 != ',' || c2 != ',' || c3 != ',' || c4 != ',' || c5 != ',' || c6 != ',') {
            file.clear();
            getline(file, line);
            cout << "[Warning] Corrupted student line skipped." << endl;
            continue;
        }

        getline(file, s.room, ',');
        getline(file, s.name);

        // Check that the numbers are valid and not negative
        if (s.rollNo <= 0 || s.joinDay < 1 || s.joinDay > 31 || s.meals < 0 || s.guestMeals < 0 || s.leaveDays < 0 || (s.isLate != 0 && s.isLate != 1)) {
            cout << "[Warning] Student line with invalid values skipped." << endl;
            continue;
        }

        list[count] = s;
        count++;
    }

    file.close();
    return count;
}

void saveStudents(Student list[], int count) {
    makeBackup("students.csv");
    ofstream file("students.csv");
    if (!file.is_open()) {
        cout << "Error: students.csv could not be saved!" << endl;
        return;
    }

    file << "RollNo,JoinDay,Meals,GuestMeals,LeaveDays,IsLate,Room,Name" << endl;
    for (int i = 0; i < count; i++) {
        file << list[i].rollNo << ","
             << list[i].joinDay << ","
             << list[i].meals << ","
             << list[i].guestMeals << ","
             << list[i].leaveDays << ","
             << list[i].isLate << ","
             << list[i].room << ","
             << list[i].name << endl;
    }

    file.close();
}

// Loads wastage.csv
int loadMenus(DailyMenu logs[]) {
    ifstream file("wastage.csv");
    if (!file.is_open()) {
        return 0;
    }

    string line;
    getline(file, line); // Skip the header

    int count = 0;
    while (count < MAX_DAYS) {
        DailyMenu m;
        char c1, c2, c3;

        if (!(file >> m.day)) {
            if (file.eof()) break;
            file.clear();
            getline(file, line);
            cout << "[Warning] Corrupted wastage line skipped." << endl;
            continue;
        }

        if (!(file >> c1 >> m.cooked >> c2 >> m.eaten >> c3)
            || c1 != ',' || c2 != ',' || c3 != ',') {
            file.clear();
            getline(file, line);
            cout << "[Warning] Corrupted wastage line skipped." << endl;
            continue;
        }

        getline(file, m.menuName);

        if (m.day < 1 || m.day > 31 || m.cooked < 0 || m.eaten < 0) {
            cout << "[Warning] Wastage values with invalid data were skipped." << endl;
            continue;
        }

        logs[count] = m;
        count++;
    }

    file.close();
    return count;
}

void saveMenus(DailyMenu logs[], int count) {
    makeBackup("wastage.csv");
    ofstream file("wastage.csv");
    if (!file.is_open()) {
        return;
    }

    file << "Day,Cooked,Eaten,MenuName" << endl;
    for (int i = 0; i < count; i++) {
        file << logs[i].day << ","
             << logs[i].cooked << ","
             << logs[i].eaten << ","
             << logs[i].menuName << endl;
    }

    file.close();
}