#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "../include/employee.h"

#define EMPLOYEE_FILE "data/employees.dat"
#define ATTENDANCE_FILE "data/attendance.dat"
#define DEFAULT_LEAVE_BALANCE 12

static Employee employees[MAX_EMPLOYEES];
static int employeeCount = 0;

/* ---------- Input helpers ---------- */

static void readLine(const char *prompt, char *buffer, size_t size) {
    int ch;
    printf("%s", prompt);
    if (fgets(buffer, (int)size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {
        while ((ch = getchar()) != '\n' && ch != EOF) { }
    }
}

static int readInt(const char *prompt, int minValue, int maxValue) {
    char line[100];
    char *end;
    long value;

    for (;;) {
        readLine(prompt, line, sizeof(line));
        errno = 0;
        value = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) end++;
        if (line[0] != '\0' && *end == '\0' && errno == 0 &&
            value >= minValue && value <= maxValue) {
            return (int)value;
        }
        printf("Please enter a whole number between %d and %d.\n", minValue, maxValue);
    }
}

static double readDouble(const char *prompt, double minValue, double maxValue) {
    char line[100];
    char *end;
    double value;

    for (;;) {
        readLine(prompt, line, sizeof(line));
        errno = 0;
        value = strtod(line, &end);
        while (isspace((unsigned char)*end)) end++;
        if (line[0] != '\0' && *end == '\0' && errno == 0 &&
            value >= minValue && value <= maxValue) {
            return value;
        }
        printf("Please enter a valid amount between %.2f and %.2f.\n", minValue, maxValue);
    }
}

static void readRequiredText(const char *prompt, char *buffer, size_t size) {
    do {
        readLine(prompt, buffer, size);
        if (buffer[0] == '\0') printf("This field cannot be empty.\n");
    } while (buffer[0] == '\0');
}

static void pauseScreen(void) {
    char temp[8];
    readLine("\nPress Enter to continue...", temp, sizeof(temp));
}

static int findEmployeeIndex(int id) {
    for (int i = 0; i < employeeCount; i++) {
        if (employees[i].id == id) return i;
    }
    return -1;
}

/* ---------- File storage ---------- */

static void loadEmployees(void) {
    FILE *fp = fopen(EMPLOYEE_FILE, "rb");
    if (!fp) {
        employeeCount = 0; /* First run: file does not exist yet. */
        return;
    }

    employeeCount = (int)fread(employees, sizeof(Employee), MAX_EMPLOYEES, fp);
    fclose(fp);
}

static int saveEmployees(void) {
    FILE *fp = fopen(EMPLOYEE_FILE, "wb");
    if (!fp) {
        printf("Could not save employee data. Make sure the data folder exists.\n");
        return 0;
    }
    if (fwrite(employees, sizeof(Employee), (size_t)employeeCount, fp) != (size_t)employeeCount) {
        printf("Error while writing employee data.\n");
        fclose(fp);
        return 0;
    }
    fclose(fp);
    return 1;
}

static int employeeExists(int id) {
    return findEmployeeIndex(id) >= 0;
}

/* ---------- Employee operations ---------- */

static void printEmployee(const Employee *e) {
    printf("\nEmployee ID : %d\n", e->id);
    printf("Name        : %s\n", e->name);
    printf("Age         : %d\n", e->age);
    printf("Department  : %s\n", e->department);
    printf("Designation : %s\n", e->designation);
    printf("Phone       : %s\n", e->phone);
    printf("Email       : %s\n", e->email);
    printf("Basic Salary: %.2f\n", e->basicSalary);
    printf("Leave left  : %d days\n", e->leaveBalance);
}

static void addEmployee(void) {
    Employee e;

    if (employeeCount >= MAX_EMPLOYEES) {
        printf("Employee limit reached (%d).\n", MAX_EMPLOYEES);
        return;
    }

    printf("\n--- Add Employee ---\n");
    e.id = readInt("Enter employee ID: ", 1, 999999999);
    if (employeeExists(e.id)) {
        printf("That employee ID already exists. IDs must be unique.\n");
        return;
    }

    readRequiredText("Enter full name: ", e.name, sizeof(e.name));
    e.age = readInt("Enter age (18-100): ", 18, 100);
    readRequiredText("Enter department: ", e.department, sizeof(e.department));
    readRequiredText("Enter designation: ", e.designation, sizeof(e.designation));
    readRequiredText("Enter phone number: ", e.phone, sizeof(e.phone));
    readRequiredText("Enter email: ", e.email, sizeof(e.email));
    e.basicSalary = readDouble("Enter monthly basic salary: ", 0.0, 100000000.0);
    e.leaveBalance = DEFAULT_LEAVE_BALANCE;

    employees[employeeCount++] = e;
    if (saveEmployees()) printf("\nEmployee added and saved successfully.\n");
}

static void viewEmployees(void) {
    printf("\n--- All Employees (%d) ---\n", employeeCount);
    if (employeeCount == 0) {
        printf("No employee records found.\n");
        return;
    }

    printf("%-8s %-22s %-5s %-18s %-14s %12s\n",
           "ID", "NAME", "AGE", "DEPARTMENT", "DESIGNATION", "BASIC SALARY");
    printf("--------------------------------------------------------------------------------------\n");
    for (int i = 0; i < employeeCount; i++) {
        printf("%-8d %-22.22s %-5d %-18.18s %-14.14s %12.2f\n",
               employees[i].id, employees[i].name, employees[i].age,
               employees[i].department, employees[i].designation,
               employees[i].basicSalary);
    }
}

static void searchEmployee(void) {
    int id = readInt("\nEnter employee ID to search: ", 1, 999999999);
    int index = findEmployeeIndex(id);
    if (index < 0) {
        printf("No employee found with ID %d.\n", id);
        return;
    }
    printEmployee(&employees[index]);
}

static void updateEmployee(void) {
    int id = readInt("\nEnter employee ID to update: ", 1, 999999999);
    int index = findEmployeeIndex(id);
    if (index < 0) {
        printf("No employee found with ID %d.\n", id);
        return;
    }

    Employee *e = &employees[index];
    printf("\nCurrent employee details:\n");
    printEmployee(e);
    printf("\nEnter the new details.\n");
    readRequiredText("New full name: ", e->name, sizeof(e->name));
    e->age = readInt("New age (18-100): ", 18, 100);
    readRequiredText("New department: ", e->department, sizeof(e->department));
    readRequiredText("New designation: ", e->designation, sizeof(e->designation));
    readRequiredText("New phone number: ", e->phone, sizeof(e->phone));
    readRequiredText("New email: ", e->email, sizeof(e->email));
    e->basicSalary = readDouble("New monthly basic salary: ", 0.0, 100000000.0);

    if (saveEmployees()) printf("Employee updated successfully.\n");
}

static void deleteEmployee(void) {
    int id = readInt("\nEnter employee ID to delete: ", 1, 999999999);
    int index = findEmployeeIndex(id);
    if (index < 0) {
        printf("No employee found with ID %d.\n", id);
        return;
    }

    char confirm[10];
    printf("Delete %s (ID %d)? Type Y to confirm: ", employees[index].name, id);
    readLine("", confirm, sizeof(confirm));
    if (toupper((unsigned char)confirm[0]) != 'Y') {
        printf("Deletion cancelled.\n");
        return;
    }

    for (int i = index; i < employeeCount - 1; i++) {
        employees[i] = employees[i + 1];
    }
    employeeCount--;
    if (saveEmployees()) printf("Employee deleted successfully.\n");
}

/* ---------- Salary and reports ---------- */

static void salaryCalculator(void) {
    int id = readInt("\nEnter employee ID: ", 1, 999999999);
    int index = findEmployeeIndex(id);
    if (index < 0) {
        printf("Employee not found.\n");
        return;
    }

    const Employee *e = &employees[index];
    double allowance = e->basicSalary * 0.20;
    double deduction = e->basicSalary * 0.10;
    double gross = e->basicSalary + allowance;
    double net = gross - deduction;

    printf("\n--- Salary Slip (illustrative calculation) ---\n");
    printf("Employee : %s (ID %d)\n", e->name, e->id);
    printf("Basic    : %.2f\n", e->basicSalary);
    printf("Allowance (20%%): %.2f\n", allowance);
    printf("Deduction (10%% of basic): %.2f\n", deduction);
    printf("Gross    : %.2f\n", gross);
    printf("Net pay  : %.2f\n", net);
    printf("\nNote: These rates are sample project rules, not statutory payroll advice.\n");
}

static void generateReport(void) {
    double totalSalary = 0.0;
    for (int i = 0; i < employeeCount; i++) totalSalary += employees[i].basicSalary;

    printf("\n--- Employee Summary Report ---\n");
    printf("Total employees       : %d\n", employeeCount);
    printf("Total monthly basic pay: %.2f\n", totalSalary);
    if (employeeCount > 0)
        printf("Average basic salary  : %.2f\n", totalSalary / employeeCount);
    else
        printf("Average basic salary  : 0.00\n");
}

/* ---------- Sorting ---------- */

static void sortEmployees(void) {
    if (employeeCount < 2) {
        printf("Not enough employees to sort.\n");
        return;
    }

    printf("\nSort by:\n1. Employee ID\n2. Name\n3. Basic salary\n");
    int choice = readInt("Choose: ", 1, 3);

    for (int i = 0; i < employeeCount - 1; i++) {
        for (int j = 0; j < employeeCount - i - 1; j++) {
            int shouldSwap = 0;
            if (choice == 1 && employees[j].id > employees[j + 1].id) shouldSwap = 1;
            if (choice == 2 && strcmp(employees[j].name, employees[j + 1].name) > 0) shouldSwap = 1;
            if (choice == 3 && employees[j].basicSalary > employees[j + 1].basicSalary) shouldSwap = 1;
            if (shouldSwap) {
                Employee temp = employees[j];
                employees[j] = employees[j + 1];
                employees[j + 1] = temp;
            }
        }
    }

    saveEmployees();
    printf("Employees sorted and saved.\n");
    viewEmployees();
}

/* ---------- Attendance ---------- */

static void markAttendance(void) {
    int id = readInt("\nEnter employee ID: ", 1, 999999999);
    if (!employeeExists(id)) {
        printf("Employee not found. Add the employee first.\n");
        return;
    }

    char date[11];
    char statusLine[10];
    readRequiredText("Enter date (YYYY-MM-DD): ", date, sizeof(date));
    if (strlen(date) != 10 || date[4] != '-' || date[7] != '-') {
        printf("Date must use YYYY-MM-DD format.\n");
        return;
    }

    readRequiredText("Enter status (P = Present, A = Absent): ", statusLine, sizeof(statusLine));
    char status = (char)toupper((unsigned char)statusLine[0]);
    if ((status != 'P' && status != 'A') || statusLine[1] != '\0') {
        printf("Status must be P or A.\n");
        return;
    }

    FILE *fp = fopen(ATTENDANCE_FILE, "ab");
    if (!fp) {
        printf("Could not open attendance file. Check that the data folder exists.\n");
        return;
    }

    Attendance record;
    record.employeeId = id;
    strcpy(record.date, date);
    record.status = status;

    if (fwrite(&record, sizeof(record), 1, fp) == 1)
        printf("Attendance recorded successfully.\n");
    else
        printf("Could not write attendance record.\n");
    fclose(fp);
}

static void attendanceReport(void) {
    int id = readInt("\nEnter employee ID for attendance report: ", 1, 999999999);
    if (!employeeExists(id)) {
        printf("Employee not found.\n");
        return;
    }

    FILE *fp = fopen(ATTENDANCE_FILE, "rb");
    if (!fp) {
        printf("No attendance records found yet.\n");
        return;
    }

    Attendance record;
    int present = 0, absent = 0;
    printf("\nAttendance for employee ID %d:\n", id);
    printf("%-14s %s\n", "DATE", "STATUS");
    while (fread(&record, sizeof(record), 1, fp) == 1) {
        if (record.employeeId == id) {
            printf("%-14s %s\n", record.date,
                   record.status == 'P' ? "Present" : "Absent");
            if (record.status == 'P') present++;
            else absent++;
        }
    }
    fclose(fp);
    printf("Present: %d | Absent: %d\n", present, absent);
}

/* ---------- Leave management ---------- */

static void applyLeave(void) {
    int id = readInt("\nEnter employee ID: ", 1, 999999999);
    int index = findEmployeeIndex(id);
    if (index < 0) {
        printf("Employee not found.\n");
        return;
    }

    printf("Available leave balance: %d days\n", employees[index].leaveBalance);
    int days = readInt("Number of leave days to apply: ", 1, 365);
    if (days > employees[index].leaveBalance) {
        printf("Insufficient leave balance. Request not recorded.\n");
        return;
    }

    employees[index].leaveBalance -= days;
    if (saveEmployees())
        printf("Leave approved for this project demonstration. Remaining balance: %d days.\n",
               employees[index].leaveBalance);
}

/* ---------- Main menu ---------- */

static void showMenu(void) {
    printf("\n============================================\n");
    printf("        EMPLOYEE MANAGEMENT SYSTEM\n");
    printf("============================================\n");
    printf(" 1. Add employee\n");
    printf(" 2. View all employees\n");
    printf(" 3. Search employee by ID\n");
    printf(" 4. Update employee\n");
    printf(" 5. Delete employee\n");
    printf(" 6. Salary calculator / salary slip\n");
    printf(" 7. Mark attendance\n");
    printf(" 8. View attendance report\n");
    printf(" 9. Apply for leave\n");
    printf("10. Sort employees\n");
    printf("11. Generate summary report\n");
    printf(" 0. Exit\n");
    printf("--------------------------------------------\n");
}

int main(void) {
    loadEmployees();

    for (;;) {
        showMenu();
        int choice = readInt("Enter your choice: ", 0, 11);

        switch (choice) {
            case 1: addEmployee(); break;
            case 2: viewEmployees(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: salaryCalculator(); break;
            case 7: markAttendance(); break;
            case 8: attendanceReport(); break;
            case 9: applyLeave(); break;
            case 10: sortEmployees(); break;
            case 11: generateReport(); break;
            case 0:
                printf("Thank you for using Employee Management System.\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }

        pauseScreen();
    }
}
