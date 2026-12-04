// File: 07_file_io_binary_random_access.c
// Purpose: Write structs to a binary .dat file, jump directly to any record via fseek(), and update in-place

#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    char name[40];
    float cgpa;
} StudentRecord;

int main() {
    const char *db_file = "students_db.dat";

    // Initial records to store in binary format
    StudentRecord initial_data[3] = {
        {101, "Ananya Singh", 8.75f},
        {102, "Rohan Mehta",  8.20f},
        {103, "Kabir Verma",  9.15f}
    };

    // 1. Write binary array directly to disk
    FILE *fp = fopen(db_file, "wb");
    if (!fp) {
        perror("Failed to create binary file");
        return 1;
    }
    fwrite(initial_data, sizeof(StudentRecord), 3, fp);
    fclose(fp);

    // 2. Open in binary read/write mode ("r+b") and check file size using fseek + ftell
    fp = fopen(db_file, "r+b");
    if (!fp) {
        perror("Failed to open binary file");
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    long file_bytes = ftell(fp);
    long total_records = file_bytes / (long)sizeof(StudentRecord);

    printf("--- Binary File Metadata ---\n");
    printf("File Size      : %ld bytes\n", file_bytes);
    printf("Record Size    : %zu bytes\n", sizeof(StudentRecord));
    printf("Total Records  : %ld\n\n", total_records);

    // 3. Random access: jump straight to record #index without scanning earlier records
    int record_num;
    printf("Enter record number to fetch directly (1 to %ld): ", total_records);
    scanf("%d", &record_num);

    if (record_num < 1 || record_num > total_records) {
        printf("Invalid record number!\n");
        fclose(fp);
        return 0;
    }

    long offset = (long)(record_num - 1) * (long)sizeof(StudentRecord);
    fseek(fp, offset, SEEK_SET);

    StudentRecord rec;
    fread(&rec, sizeof(StudentRecord), 1, fp);
    printf("Fetched Record #%d -> ID: %d | Name: %s | CGPA: %.2f\n",
           record_num, rec.id, rec.name, rec.cgpa);

    // 4. In-place binary update at the exact same offset
    printf("Enter new CGPA to update this record in-place: ");
    scanf("%f", &rec.cgpa);

    fseek(fp, offset, SEEK_SET);
    fwrite(&rec, sizeof(StudentRecord), 1, fp);
    fflush(fp);

    // 5. Rewind to start and print all records to confirm persistence
    rewind(fp);
    printf("\n--- Updated Binary Database ---\n");
    while (fread(&rec, sizeof(StudentRecord), 1, fp) == 1) {
        printf("ID: %d | Name: %-15s | CGPA: %.2f\n", rec.id, rec.name, rec.cgpa);
    }

    fclose(fp);
    return 0;
}
