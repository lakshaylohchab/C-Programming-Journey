// File: 01_student_record_manager.c
// Project 1 (Basic): Persistent Student Record Management System
// Concepts: Structs, Binary File I/O (fread/fwrite/fseek), Safe Input Parsing, CSV Export
// Compile: gcc -Wall -Wextra -std=c11 01_student_record_manager.c -o student_manager

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define DB_FILE     "students_db.dat"
#define TEMP_FILE   "students_temp.dat"
#define EXPORT_FILE "students_export.csv"

#define NAME_LEN    50
#define DEPT_LEN    30

typedef struct {
    int roll;
    char name[NAME_LEN];
    char department[DEPT_LEN];
    float cgpa;
} Student;

// --- Safe Input Utilities ---

static void read_line(const char *prompt, char *buf, size_t size) {
    printf("%s", prompt);
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }

    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    } else {
        // Flush excess characters if input exceeded buffer size
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
}

static int read_int(const char *prompt, int *out_val) {
    char buf[64];
    char *endptr = NULL;

    read_line(prompt, buf, sizeof(buf));
    if (buf[0] == '\0') return 0;

    long val = strtol(buf, &endptr, 10);
    while (*endptr == ' ' || *endptr == '\t') endptr++;
    if (*endptr != '\0') return 0;

    *out_val = (int)val;
    return 1;
}

static int read_float(const char *prompt, float *out_val) {
    char buf[64];
    char *endptr = NULL;

    read_line(prompt, buf, sizeof(buf));
    if (buf[0] == '\0') return 0;

    float val = strtof(buf, &endptr);
    while (*endptr == ' ' || *endptr == '\t') endptr++;
    if (*endptr != '\0') return 0;

    *out_val = val;
    return 1;
}

// Portable case-insensitive substring check (works on GCC, MinGW, Clang, MSVC)
static int contains_ignore_case(const char *text, const char *pattern) {
    if (pattern[0] == '\0') return 1;

    for (size_t i = 0; text[i] != '\0'; i++) {
        size_t j = 0;
        while (pattern[j] != '\0' && text[i + j] != '\0' &&
               tolower((unsigned char)text[i + j]) == tolower((unsigned char)pattern[j])) {
            j++;
        }
        if (pattern[j] == '\0') return 1;
    }
    return 0;
}

// --- Database Helper ---

static int roll_exists(int roll) {
    FILE *fp = fopen(DB_FILE, "rb");
    if (!fp) return 0;

    Student s;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == roll) {
            fclose(fp);
            return 1;
        }
    }

    fclose(fp);
    return 0;
}

static void print_table_header(void) {
    printf("\n+----------+--------------------------+--------------------+--------+\n");
    printf("| %-8s | %-24s | %-18s | %-6s |\n", "Roll No", "Full Name", "Department", "CGPA");
    printf("+----------+--------------------------+--------------------+--------+\n");
}

static void print_student_row(const Student *s) {
    printf("| %-8d | %-24.24s | %-18.18s | %6.2f |\n",
           s->roll, s->name, s->department, s->cgpa);
}

static void print_table_footer(void) {
    printf("+----------+--------------------------+--------------------+--------+\n");
}

// --- Core CRUD Operations ---

static void add_student(void) {
    Student s;
    printf("\n--- Add New Student ---\n");

    if (!read_int("Roll Number (positive integer) : ", &s.roll) || s.roll <= 0) {
        printf("[Error] Roll number must be a positive integer.\n");
        return;
    }

    if (roll_exists(s.roll)) {
        printf("[Error] A student with Roll Number %d already exists.\n", s.roll);
        return;
    }

    read_line("Full Name                      : ", s.name, sizeof(s.name));
    if (s.name[0] == '\0') {
        printf("[Error] Name cannot be empty.\n");
        return;
    }

    read_line("Department (e.g., CSE-AIML)    : ", s.department, sizeof(s.department));
    if (s.department[0] == '\0') {
        strncpy(s.department, "General", sizeof(s.department) - 1);
        s.department[sizeof(s.department) - 1] = '\0';
    }

    if (!read_float("CGPA (0.00 to 10.00)           : ", &s.cgpa) || s.cgpa < 0.0f || s.cgpa > 10.0f) {
        printf("[Error] CGPA must be between 0.00 and 10.00.\n");
        return;
    }

    FILE *fp = fopen(DB_FILE, "ab");
    if (!fp) {
        perror("[Error] Failed to open database file");
        return;
    }

    if (fwrite(&s, sizeof(Student), 1, fp) == 1) {
        printf("[OK] Student '%s' (Roll %d) saved successfully.\n", s.name, s.roll);
    } else {
        perror("[Error] Failed to write record");
    }

    fclose(fp);
}

static void view_all_students(void) {
    FILE *fp = fopen(DB_FILE, "rb");
    if (!fp) {
        printf("\n[Info] No database found yet. Add a student first.\n");
        return;
    }

    Student s, topper;
    int count = 0;
    double cgpa_sum = 0.0;

    print_table_header();
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        print_student_row(&s);
        if (count == 0 || s.cgpa > topper.cgpa) {
            topper = s;
        }
        cgpa_sum += s.cgpa;
        count++;
    }
    print_table_footer();
    fclose(fp);

    if (count == 0) {
        printf("[Info] Database is currently empty.\n");
    } else {
        printf("Total Students : %d | Class Avg CGPA : %.2f | Topper : %s (%.2f)\n",
               count, cgpa_sum / count, topper.name, topper.cgpa);
    }
}

static void search_students(void) {
    FILE *fp = fopen(DB_FILE, "rb");
    if (!fp) {
        printf("\n[Info] No database found yet.\n");
        return;
    }

    int mode = 0;
    printf("\n--- Search Students ---\n");
    printf("1. Search by Roll Number\n");
    printf("2. Search by Name (partial, case-insensitive)\n");
    if (!read_int("Choose option (1 or 2): ", &mode) || (mode != 1 && mode != 2)) {
        printf("[Error] Invalid search option.\n");
        fclose(fp);
        return;
    }

    Student s;
    int matches = 0;

    if (mode == 1) {
        int target_roll = 0;
        if (!read_int("Enter Roll Number: ", &target_roll)) {
            printf("[Error] Invalid Roll Number.\n");
            fclose(fp);
            return;
        }

        while (fread(&s, sizeof(Student), 1, fp) == 1) {
            if (s.roll == target_roll) {
                print_table_header();
                print_student_row(&s);
                print_table_footer();
                matches = 1;
                break;
            }
        }
    } else {
        char query[NAME_LEN];
        read_line("Enter Name keyword: ", query, sizeof(query));

        while (fread(&s, sizeof(Student), 1, fp) == 1) {
            if (contains_ignore_case(s.name, query)) {
                if (matches == 0) print_table_header();
                print_student_row(&s);
                matches++;
            }
        }
        if (matches > 0) print_table_footer();
    }

    fclose(fp);
    if (matches == 0) {
        printf("[Info] No matching records found.\n");
    } else {
        printf("Found %d matching record(s).\n", matches);
    }
}

static void update_student(void) {
    FILE *fp = fopen(DB_FILE, "r+b");
    if (!fp) {
        printf("\n[Info] No database found yet.\n");
        return;
    }

    int target_roll = 0;
    printf("\n--- Update Student Record ---\n");
    if (!read_int("Enter Roll Number to update: ", &target_roll)) {
        printf("[Error] Invalid Roll Number.\n");
        fclose(fp);
        return;
    }

    Student s;
    int found = 0;

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == target_roll) {
            found = 1;
            printf("\nCurrent Record -> Name: %s | Dept: %s | CGPA: %.2f\n",
                   s.name, s.department, s.cgpa);
            printf("(Press Enter without typing to keep the current value)\n");

            char input[NAME_LEN];
            read_line("New Full Name   : ", input, sizeof(input));
            if (input[0] != '\0') {
                strncpy(s.name, input, sizeof(s.name) - 1);
                s.name[sizeof(s.name) - 1] = '\0';
            }

            read_line("New Department  : ", input, sizeof(input));
            if (input[0] != '\0') {
                strncpy(s.department, input, sizeof(s.department) - 1);
                s.department[sizeof(s.department) - 1] = '\0';
            }

            read_line("New CGPA        : ", input, sizeof(input));
            if (input[0] != '\0') {
                char *endptr = NULL;
                float new_cgpa = strtof(input, &endptr);
                while (*endptr == ' ' || *endptr == '\t') endptr++;
                if (*endptr == '\0' && new_cgpa >= 0.0f && new_cgpa <= 10.0f) {
                    s.cgpa = new_cgpa;
                } else {
                    printf("[Warning] Invalid CGPA entered; keeping previous value (%.2f).\n", s.cgpa);
                }
            }

            // Seek back by one record size to overwrite in-place
            fseek(fp, -(long)sizeof(Student), SEEK_CUR);
            if (fwrite(&s, sizeof(Student), 1, fp) == 1) {
                printf("[OK] Record for Roll %d updated successfully.\n", s.roll);
            } else {
                perror("[Error] Failed to update record");
            }
            break;
        }
    }

    fclose(fp);
    if (!found) {
        printf("[Info] Roll Number %d not found.\n", target_roll);
    }
}

static void delete_student(void) {
    FILE *fp = fopen(DB_FILE, "rb");
    if (!fp) {
        printf("\n[Info] No database found yet.\n");
        return;
    }

    int target_roll = 0;
    printf("\n--- Delete Student Record ---\n");
    if (!read_int("Enter Roll Number to delete: ", &target_roll)) {
        printf("[Error] Invalid Roll Number.\n");
        fclose(fp);
        return;
    }

    FILE *temp_fp = fopen(TEMP_FILE, "wb");
    if (!temp_fp) {
        perror("[Error] Failed to create temporary file");
        fclose(fp);
        return;
    }

    Student s;
    int deleted = 0;

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.roll == target_roll) {
            deleted = 1;
            continue; // Skip writing this record
        }
        fwrite(&s, sizeof(Student), 1, temp_fp);
    }

    // Close both handles before remove/rename (required on Windows/MinGW)
    fclose(fp);
    fclose(temp_fp);

    if (deleted) {
        if (remove(DB_FILE) == 0 && rename(TEMP_FILE, DB_FILE) == 0) {
            printf("[OK] Student with Roll Number %d deleted.\n", target_roll);
        } else {
            perror("[Error] Could not finalize file replacement");
        }
    } else {
        remove(TEMP_FILE);
        printf("[Info] Roll Number %d not found.\n", target_roll);
    }
}

static void export_to_csv(void) {
    FILE *fp = fopen(DB_FILE, "rb");
    if (!fp) {
        printf("\n[Info] No database found to export.\n");
        return;
    }

    FILE *csv = fopen(EXPORT_FILE, "w");
    if (!csv) {
        perror("[Error] Failed to create CSV file");
        fclose(fp);
        return;
    }

    fprintf(csv, "Roll,Name,Department,CGPA\n");
    Student s;
    int count = 0;

    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        fprintf(csv, "%d,\"%s\",\"%s\",%.2f\n", s.roll, s.name, s.department, s.cgpa);
        count++;
    }

    fclose(fp);
    fclose(csv);
    printf("\n[OK] Exported %d student record(s) to '%s'.\n", count, EXPORT_FILE);
}

// --- Entry Point ---

int main(void) {
    int choice = 0;

    while (1) {
        printf("\n========================================\n");
        printf("      STUDENT RECORD MANAGER (v1.0)     \n");
        printf("========================================\n");
        printf("1. Add Student\n");
        printf("2. View All Students\n");
        printf("3. Search Student\n");
        printf("4. Update Student\n");
        printf("5. Delete Student\n");
        printf("6. Export Records to CSV\n");
        printf("7. Exit\n");
        printf("----------------------------------------\n");

        if (!read_int("Select an option (1-7): ", &choice)) {
            printf("[Error] Please enter a valid number between 1 and 7.\n");
            continue;
        }

        switch (choice) {
            case 1: add_student();       break;
            case 2: view_all_students(); break;
            case 3: search_students();   break;
            case 4: update_student();    break;
            case 5: delete_student();    break;
            case 6: export_to_csv();     break;
            case 7:
                printf("Exiting Student Record Manager. Goodbye!\n");
                return 0;
            default:
                printf("[Error] Option out of range. Choose 1 to 7.\n");
        }
    }
}
