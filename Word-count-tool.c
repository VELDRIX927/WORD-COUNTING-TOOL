#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Structure to hold text statistics
typedef struct {
    long words;
    long chars_with_spaces;
    long chars_without_spaces;
    long lines;
} TextStats;

// Function prototypes
void countFromConsole(void);
void countFromFile(void);
void displayResults(TextStats stats);

int main() {
    int choice;

    while (1) {
        printf("\n=========================================\n");
        printf("        WORD COUNTING TOOL IN C          \n");
        printf("=========================================\n");
        printf("1. Count from Direct Text Input\n");
        printf("2. Count from a Text File (.txt)\n");
        printf("3. Exit\n");
        printf("-----------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number (1-3).\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }
        while (getchar() != '\n'); // Clear trailing newline

        switch (choice) {
            case 1:
                countFromConsole();
                break;
            case 2:
                countFromFile();
                break;
            case 3:
                printf("Exiting program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please select 1, 2, or 3.\n");
        }
    }
    return 0;
}

// Module 1: Count words, characters, and lines from direct console input
void countFromConsole(void) {
    TextStats stats = {0, 0, 0, 0};
    int ch;
    int in_word = 0;

    printf("\nEnter or paste your text below.\n");
    printf("(Press Ctrl+Z then Enter on Windows, or Ctrl+D on Linux/Mac to finish):\n");
    printf("-----------------------------------------\n");

    while ((ch = getchar()) != EOF) {
        stats.chars_with_spaces++;

        if (ch == '\n') {
            stats.lines++;
        }

        if (!isspace((unsigned char)ch)) {
            stats.chars_without_spaces++;
            if (!in_word) {
                in_word = 1;
                stats.words++;
            }
        } else {
            in_word = 0;
        }
    }

    // Clear EOF state on stdin so the menu loop can continue reading
    clearerr(stdin);

    // Count the last line if text didn't end with a newline
    if (stats.chars_with_spaces > 0 && stats.lines == 0) {
        stats.lines = 1;
    }

    displayResults(stats);
}

// Module 2: Count words, characters, and lines from an external .txt file
void countFromFile(void) {
    char filename[256];
    FILE *file;
    TextStats stats = {0, 0, 0, 0};
    int ch;
    int in_word = 0;
    int last_char = '\0';

    printf("\nEnter file name (e.g., sample.txt): ");
    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        printf("Error reading file name.\n");
        return;
    }

    // Remove trailing newline from fgets
    for (int i = 0; filename[i] != '\0'; i++) {
        if (filename[i] == '\n') {
            filename[i] = '\0';
            break;
        }
    }

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'. Check the file name or path.\n", filename);
        return;
    }

    while ((ch = fgetc(file)) != EOF) {
        last_char = ch;
        stats.chars_with_spaces++;

        if (ch == '\n') {
            stats.lines++;
        }

        if (!isspace((unsigned char)ch)) {
            stats.chars_without_spaces++;
            if (!in_word) {
                in_word = 1;
                stats.words++;
            }
        } else {
            in_word = 0;
        }
    }

    // If the file is non-empty and the last line didn't end with '\n', count that final line
    if (stats.chars_with_spaces > 0 && last_char != '\n') {
        stats.lines++;
    }

    fclose(file);
    displayResults(stats);
}

// Module 3: Display formatted statistics
void displayResults(TextStats stats) {
    printf("\n--- Text Analysis Result ---\n");
    printf("Total Words      : %ld\n", stats.words);
    printf("Total Characters : %ld (including spaces)\n", stats.chars_with_spaces);
    printf("Characters Only  : %ld (excluding spaces)\n", stats.chars_without_spaces);
    printf("Total Lines      : %ld\n", stats.lines);
    printf("-----------------------------------------\n");
}
