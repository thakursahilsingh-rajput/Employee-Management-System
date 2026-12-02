# Employee Management System (C)

A console-based semester project demonstrating C structures, functions, arrays,
input validation, and binary file handling.

## Features

- Add, view, search, update, and delete employee records
- Store employee records between program runs
- Calculate an illustrative salary slip (20% allowance and 10% deduction)
- Mark and view attendance
- Apply for leave using a 12-day demonstration leave balance
- Sort employees by ID, name, or basic salary
- Generate a basic employee/payroll summary report
- Validate numeric input and prevent duplicate employee IDs

## Requirements

- GCC compiler
- Windows with MSYS2 UCRT64, or another environment with GCC
- The `data` directory must exist beside the executable's working directory

## Folder structure

```text
Employee-Management-System/
├── include/
│   └── employee.h
├── src/
│   └── main.c
├── data/
│   └── (created data files at runtime)
├── .gitignore
├── Makefile
└── README.md
```

## Compile on Windows PowerShell

Run these commands from the project root:

```powershell
gcc -Wall -Wextra -std=c11 src/main.c -o employee.exe
.\employee.exe
```

## Compile on MSYS2 UCRT64 / Linux / macOS

From the project root:

```bash
gcc -Wall -Wextra -std=c11 src/main.c -o employee
./employee
```

## Important notes

- The program stores employee and attendance records in binary files:
  `data/employees.dat` and `data/attendance.dat`.
- Do not delete these files if you want to keep your test records.
- Binary structure files are intended for this learning project and are not a
  portable database format across different compilers/platforms or changed
  structure definitions.
- Salary percentages and leave rules are sample academic-project rules. They
  are not legal or statutory payroll calculations.
- Use fictional employee data for demonstrations. Do not upload real personal
  information to a public GitHub repository.

## GitHub

Initialize and upload the project:

```bash
git init
git add .
git commit -m "Initial employee management system"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/Employee-Management-System.git
git push -u origin main
```
