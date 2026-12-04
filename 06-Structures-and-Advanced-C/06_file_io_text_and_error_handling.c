// File: 06_file_io_text_and_error_handling.c
// Purpose: Create, write, append, and read text files while demonstrating errno and perror()

#include <stdio.h>
#include <errno.h>
#include <string.h>

int main() {
    const char *filename = "sample_notes.txt";
    FILE *fp = NULL;

    // 1. Write mode ("w") - creates file or overwrites existing content
    fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file for writing");
        return 1;
    }
    fprintf(fp, "Line 1: C File Handling Basics\n");
    fprintf(fp, "Line 2: Writing structured text with fprintf().\n");
    fclose(fp);
    printf("[OK] Created and wrote initial content to '%s'.\n", filename);

    // 2. Append mode ("a") - preserves existing text and adds at the end
    fp = fopen(filename, "a");
    if (fp == NULL) {
        perror("Error opening file for appending");
        return 1;
    }
    char user_note[200];
    printf("Enter a custom note to append to '%s': ", filename);
    fgets(user_note, sizeof(user_note), stdin);
    fprintf(fp, "Line 3: %s", user_note);
    fclose(fp);
    printf("[OK] Appended your note.\n\n");

    // 3. Read mode ("r") - read back line-by-line and count lines/characters
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file for reading");
        return 1;
    }

    char buffer[256];
    int line_count = 0, char_count = 0;
    printf("--- Contents of '%s' ---\n", filename);
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
        line_count++;
        char_count += (int)strlen(buffer);
    }
    fclose(fp);
    printf("\nSummary: %d lines, %d total characters.\n\n", line_count, char_count);

    // 4. Demonstrating errno and perror() on a missing file
    printf("--- Error Handling Demonstration ---\n");
    const char *missing = "non_existent_file_xyz.txt";
    fp = fopen(missing, "r");
    if (fp == NULL) {
        printf("Failed to open '%s'\n", missing);
        printf("errno code     : %d\n", errno);
        printf("strerror() msg : %s\n", strerror(errno));
        perror("perror() output");
    } else {
        fclose(fp);
    }

    return 0;
}
