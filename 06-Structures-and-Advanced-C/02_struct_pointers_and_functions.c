// File: 02_struct_pointers_and_functions.c
// Purpose: Use typedef, pass structures to functions via pointers, and access members using '->'
// Sample Input: ID = 501, Name = "Priya Verma", Salary = 65000, Raise = 12.5

#include <stdio.h>

typedef struct {
    int id;
    char name[50];
    double salary;
} Employee;

// const pointer prevents accidental modification while avoiding copying the whole struct
void display_employee(const Employee *emp);
void apply_salary_raise(Employee *emp, double percent);

int main() {
    Employee emp;
    double raise_pct;

    printf("Enter Employee ID     : ");
    scanf("%d", &emp.id);

    printf("Enter Employee Name   : ");
    scanf(" %49[^\n]", emp.name);

    printf("Enter Current Salary  : ");
    scanf("%lf", &emp.salary);

    printf("Enter Raise Percent   : ");
    scanf("%lf", &raise_pct);

    printf("\n--- Before Salary Appraisal ---\n");
    display_employee(&emp);

    apply_salary_raise(&emp, raise_pct);

    printf("\n--- After %.2f%% Appraisal ---\n", raise_pct);
    display_employee(&emp);

    return 0;
}

void display_employee(const Employee *emp) {
    printf("ID     : %d\n", emp->id);
    printf("Name   : %s\n", emp->name);
    printf("Salary : Rs. %.2lf\n", emp->salary);
}

void apply_salary_raise(Employee *emp, double percent) {
    if (percent > 0) {
        emp->salary += emp->salary * (percent / 100.0);
    }
}
