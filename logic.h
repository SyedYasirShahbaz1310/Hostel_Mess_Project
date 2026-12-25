#ifndef LOGIC_H
#define LOGIC_H

#include "data.h"

// Input validation functions (prevent crashes on invalid input)
int safeInt(string msg, int minV, int maxV);
double safeDouble(string msg, double minV, double maxV);
string safeText(string msg);

// Core calculations (used by assert-based unit tests)
int findStudent(Student list[], int count, int rollNo);
double calcBill(Student s, Config cfg);
double calcWastePercent(int cooked, int eaten);

// Main features
void addStudent(Student list[], int &count, Config cfg);
void addDailyMeal(Student list[], int count);
void addLeave(Student list[], int count, Config cfg);
void setLateFee(Student list[], int count);
void viewMyBill(Student list[], int count, Config cfg);
void addDailyMenu(DailyMenu logs[], int &logCount, Config cfg);
void changeRates(Config &cfg);
void showAuditLog();
void makeMonthlyBills(Student list[], int count, Config cfg);
void makeWastageReport(DailyMenu logs[], int logCount);

#endif