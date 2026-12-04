// File: 01_student_struct_and_nested_struct.c
// Purpose: Demonstrate struct, nested structs (Date inside Student), and an array of structures
// Sample Input: N = 2, Roll = 101, Name = "Aarav Sharma", DOB = 15 08 2006, CGPA = 8.9

#include <stdio.h>

struct Date {
    int day;
    int month;
    int year;
};

struct Student {
    int roll;
    char name[50];
    struct Date dob; // Nested structure
    float cgpa;
};

int main() {
    struct Student students[50];
    int n;

    printf("Enter number of students (1 to 50): ");
    scanf("%d", &n);

    if (n <= 0 || n > 50) {
        printf("Invalid number of students!\n");
        return 0;
    }

    for (int i = 0; i < n; i++) {
        printf("\n--- Enter Details for Student %d ---\n", i + 1);
        printf("Roll Number        : ");
        scanf("%d", &students[i].roll);

        printf("Full Name          : ");
        scanf(" %49[^\n]", students[i].name);

        printf("DOB (DD MM YYYY)   : ");
        scanf("%d %d %d", &students[i].dob.day, &students[i].dob.month, &students[i].dob.year);

        printf("CGPA (0.0 to 10.0) : ");
        scanf("%f", &students[i].cgpa);
    }

    // Display all records and identify the highest CGPA
    int top_idx = 0;
    printf("\n================ Student Records ================\n");
    printf("%-8s %-22s %-12s %-6s\n", "Roll", "Name", "DOB", "CGPA");
    printf("-------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-8d %-22s %02d/%02d/%04d   %.2f\n",
               students[i].roll,
               students[i].name,
               students[i].dob.day,
               students[i].dob.month,
               students[i].dob.year,
               students[i].cgpa);

        if (students[i].cgpa > students[top_idx].cgpa) {
            top_idx = i;
        }
    }

    printf("-------------------------------------------------\n");
    printf("Top Performer: %s (Roll %d) with %.2f CGPA\n",
           students[top_idx].name, students[top_idx].roll, students[top_idx].cgpa);

    return 0;
}
