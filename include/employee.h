#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#define MAX_EMPLOYEES 500
#define NAME_LEN 60
#define DEPARTMENT_LEN 40
#define DESIGNATION_LEN 40
#define PHONE_LEN 20
#define EMAIL_LEN 60

typedef struct {
    int id;
    char name[NAME_LEN];
    int age;
    char department[DEPARTMENT_LEN];
    char designation[DESIGNATION_LEN];
    char phone[PHONE_LEN];
    char email[EMAIL_LEN];
    double basicSalary;
    int leaveBalance;
} Employee;

typedef struct {
    int employeeId;
    char date[11];       /* YYYY-MM-DD */
    char status;         /* P = present, A = absent */
} Attendance;

#endif
