#include <iostream>
#include <cassert>
#include "data.h"
#include "logic.h"
using namespace std;

bool same(double a, double b) {
    return (a - b < 0.01 && b - a < 0.01);
}

int main() {
    // Rates: Daily=350, Guest=200, Rebate=300, Late=500, TotalDays=30, Holidays=2
    Config cfg = {350.0, 200.0, 300.0, 500.0, 30, 2};

    // Test 1: Normal full month (30 - 2 holidays = 28 billable days * 350 = 9800)
    Student s1 = {101, "Ali", "A-1", 1, 50, 0, 0, 0};
    assert(same(calcBill(s1, cfg), 9800.0));

    // Test 2: Partial-month joining (Join day 16 => 15 active - 2 holidays = 13 * 350 = 4550)
    Student s2 = {102, "Bilal", "A-2", 16, 20, 0, 0, 0};
    assert(same(calcBill(s2, cfg), 4550.0));

    // Test 3: Rebate + Guest + Late fee (9800 - 4*300 + 2*200 + 500 = 9500)
    Student s3 = {103, "Hamza", "B-1", 1, 40, 2, 4, 1};
    assert(same(calcBill(s3, cfg), 9500.0));

    // Test 4: Rebate overlapping holidays / excessive leaves (never go negative)
    // Join day 26 => 5 active - 2 holidays = 3 billable. 10 leaves cap at 3: 3*350 - 3*300 = 150
    Student s4 = {104, "Usman", "C-1", 26, 0, 0, 10, 0};
    assert(same(calcBill(s4, cfg), 150.0));

    // Test 5: Food wastage percentage + zero divide safety
    assert(same(calcWastePercent(100, 75), 25.0));
    assert(same(calcWastePercent(0, 0), 0.0));

    // Test 6: Student search check
    Student arr[2] = {s1, s2};
    assert(findStudent(arr, 2, 102) == 1);
    assert(findStudent(arr, 2, 999) == -1);

    cout << "ALL 6 UNIT TESTS PASSED SUCCESSFULLY!" << endl;
    return 0;
}