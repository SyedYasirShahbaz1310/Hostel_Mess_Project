# Hostel Mess Management System

A console-based C++ application for managing hostel mess students, meal attendance, monthly bills, staff-recorded leave rebates, and food wastage. It stores records in local text and CSV files, so no database or third-party library is required.

> **Demo project:** The staff portal uses a hard-coded demo PIN (`1234`), and the student portal identifies a student by roll number only. These are not secure authentication mechanisms and should not be used for real student or financial data.

## Features

- Register students and record their roll number, name, room, and joining day.
- Record daily meals and guest meals for each student.
- Apply leave rebates and mark late fees.
- View an individual student's bill.
- Record daily menus, cooked plates, and eaten plates; calculate food wastage.
- Generate monthly bills (`monthly_bills.csv`) and an attendance summary (`monthly_report.txt`).
- Generate a food-wastage report (`wastage_report.txt`).
- Configure mess rates and holidays in `config.txt`.
- Append warden actions to `audit_log.txt` and create `.bak` copies of data files before saving.
- Run six assertion-based tests for bill calculations, wastage percentages, and student lookup.

## Requirements

- Windows
- A C++ compiler with C++11 support, such as MinGW-w64 GCC
- PowerShell or another terminal

The project uses only the C++ standard library.

## Build and run

Open PowerShell in the project directory (the directory containing `main.cpp` and `config.txt`), then compile the application:

```powershell
g++ -std=c++11 -Wall -Wextra main.cpp files.cpp logic.cpp -o hostel_mess.exe
```

Run it from that same directory:

```powershell
.\hostel_mess.exe
```

Running from the project directory matters because the application reads and writes its data files using relative paths.

### Visual Studio alternative

From a **Developer Command Prompt for Visual Studio**, compile the same source files:

```text
cl /EHsc /std:c++14 main.cpp files.cpp logic.cpp
```

Then run the generated `main.exe` from the project directory.

## Run the tests

Compile and run the standalone tests with GCC:

```powershell
g++ -std=c++11 -Wall -Wextra tests.cpp logic.cpp files.cpp -o tests.exe
.\tests.exe
```

The test program prints a success message if all six assertions pass. With Visual Studio, use:

```text
cl /EHsc /std:c++14 tests.cpp logic.cpp files.cpp
tests.exe
```

## Using the application

1. Start the program and choose the staff/warden portal or student portal.
2. At the staff prompt, enter the demo PIN `1234`.
3. Use the staff menu to register students, record meals, apply leave, update fees, enter menu/wastage data, or generate reports.
4. Use the student portal to look up a bill by roll number.
5. Choose **Save & Exit** to save the student, menu, and configuration data.

## Billing overview

The monthly bill is calculated from the configured daily rate and billable days, then adjusted for leave rebates, guest meals, and any late fee. Billable days are the student's active days in the configured month minus official holidays, with negative day counts prevented. Leave rebates are capped so the base bill cannot become negative. The recorded student meal count is included in reports but is not multiplied into the base bill.

## Files and generated data

| File | Purpose |
| --- | --- |
| `main.cpp` | Application entry point and interactive menus |
| `logic.cpp`, `logic.h` | Input validation, billing, attendance, and report operations |
| `files.cpp`, `files.h` | Loading and saving configuration and records |
| `data.h` | Shared data structures and capacity limits |
| `tests.cpp` | Assertion-based tests for core calculations |
| `config.txt` | Current mess rates, month length, and holidays |
| `students.csv` | Student records, created when student data is saved |
| `wastage.csv` | Daily menu and wastage records, created when menu data is saved |
| `audit_log.txt` | Warden audit entries, created when an audited action occurs |
| `monthly_bills.csv`, `monthly_report.txt` | Monthly billing and attendance reports |
| `wastage_report.txt` | Food-wastage report |

The application saves `.bak` backups before saving existing configuration and record files. Generated records, reports, backups, and executables are excluded from Git by `.gitignore`; keep separate backups if you need to preserve real data.

## Configuration

`config.txt` contains one setting and value per line. The checked-in example is:

```text
dailyRate 150
guestRate 201
rebatePerDay 150
lateFee 250
totalDays 30
holidays 2
```

The staff menu can update the rates and holiday count. To change the month length, edit `totalDays` in `config.txt` while the program is closed.
