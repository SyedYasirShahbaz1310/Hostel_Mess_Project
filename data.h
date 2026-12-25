#ifndef DATA_H
#define DATA_H

#include <string>
using namespace std;

const int MAX_STUDENTS = 200;
const int MAX_DAYS = 31;

// Mess rates (config.txt should load this)
struct Config {
    double dailyRate;     // daily mess rate (e.g. 350)
    double guestRate;     // one guest meal rate (e.g. 200)
    double rebatePerDay;  // Leave per day discount (e.g. 300)
    double lateFee;       // Late bill fine (e.g. 500)
    int totalDays;        // monthly days (e.g. 30)
    int holidays;         // Official mess Holidays (e.g. 2)
};

//  student  record
struct Student {
    int rollNo;
    string name;
    string room;
    int joinDay;          // Partial-month registration (1 to 30)
    int meals;            // Total meals attended
    int guestMeals;       // Total guest meals
    int leaveDays;        // Total leave/rebate days
    int isLate;           // 1 = Late fee , 0 = not  fee
};

// Daily  menu  (wastage)
struct DailyMenu {
    int day;
    string menuName;
    int cooked;           // How much  plates cooked
    int eaten;            // How much  plates eaten
};

#endif