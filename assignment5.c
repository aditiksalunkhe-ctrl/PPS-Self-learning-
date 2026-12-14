#include <stdio.h>  // Standard I/O library: printf, scanf, FILE, fopen, fprintf, fgets, fclose

int main() {
    int n = 3;          // Number of students whose records we will store
    int rollNo;         // Holds the roll number of one student
    char name[50];      // Holds one student's name (up to 49 characters + '\0')
    float marks;        // Holds one student's marks (decimal value allowed)

    /* ---------- PART 1: WRITE THE RECORDS INTO A FILE ---------- */

    // FILE * is a pointer that represents the file we are working with.
    // fopen() with mode "w" opens the file for writing. If the file doesn't
    // exist it is created; if it exists, its old content is erased.
    FILE *file = fopen("class_records.txt", "w");

    // fopen() returns NULL if the file could not be opened, so always check it.
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return 1;       // Stop the program; a non-zero value means an error
    }

    printf("--- Enter Details for %d Students ---\n", n);

    // This loop runs 3 times, once for each student (i = 0, 1, 2).
    for (int i = 0; i < n; i++) {
        printf("\nStudent %d:\n", i + 1);  // i + 1 so students are numbered 1, 2, 3

        printf("Enter Roll Number: ");
        scanf("%d", &rollNo);              // %d reads an integer; & passes its address

        printf("Enter Name: ");
        scanf(" %49[^\n]", name);          // Reads a full line (spaces allowed), max 49 chars;
                                           // the space before % skips leftover newlines

        printf("Enter Marks: ");
        scanf("%f", &marks);               // %f reads a decimal (float) value

        // fprintf() works like printf(), but writes INTO the file instead of the screen.
        // %.2f prints the marks with 2 digits after the decimal point.
        fprintf(file, "Roll: %d | Name: %s | Marks: %.2f\n",
                rollNo, name, marks);
    }

    // fclose() saves the data and releases the file.
    // Every fopen() must have a matching fclose().
    fclose(file);
    printf("\nAll %d records successfully written to 'class_records.txt'!\n\n", n);

    /* ---------- PART 2: READ THE RECORDS BACK FROM THE FILE ---------- */

    // Open the same file again, this time in "r" (read) mode.
    file = fopen("class_records.txt", "r");

    // Check again that the file opened properly.
    if (file == NULL) {
        printf("Error opening file for reading!\n");
        return 1;
    }

    printf("--- Reading Records from class_records.txt ---\n");

    char buffer[150];   // Temporary storage for one line read from the file

    // fgets() reads one line (at most 149 characters) into buffer.
    // It returns NULL at the end of the file, which stops the while loop.
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);   // The line already ends with '\n', so no extra one needed
    }

    fclose(file);       // Close the file after reading
    return 0;           // 0 means the program finished successfully
}
