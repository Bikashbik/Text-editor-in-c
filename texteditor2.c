#include <stdio.h>    // for printf, scanf, fopen
#include <stdlib.h>  // for exit()
#include <string.h>  // for strlen, strcpy

// constants — easy to change later
#define MAX_LINES  100
#define MAX_LENGTH 200

char lines[MAX_LINES][MAX_LENGTH];
int  lineCount = 0;

void addLine() {
    if (lineCount >= MAX_LINES) {
        printf("Document full!\n");
        return;
    }
    printf("Enter text: ");

    // fgets is safer than scanf for strings important
    fgets(lines[lineCount], MAX_LENGTH, stdin);

    // fgets adds '\n' at the end — remove it
    int len = strlen(lines[lineCount]);
    if (len > 0 && lines[lineCount][len - 1] == '\n') {
        lines[lineCount][len - 1] = '\0';
    }

    lineCount++;
    printf("Line added!\n");
}

void displayText() {
    if (lineCount == 0) {
        printf("(document is empty)\n");
        return;
    }

    printf("\n--- Document ---\n");

    int i;
    for (i = 0; i < lineCount; i++) {
        printf("%d: %s\n", i + 1, lines[i]);
    }

    printf("----------------\n\n");
}

void editLine() {
    displayText();
    if (lineCount == 0) return;

    int num;
    printf("Edit which line? ");
    scanf("%d", &num);
    getchar();

    if (num < 1 || num > lineCount) {
        printf("Invalid line number.\n");
        return;
    }

    printf("New text: ");
    fgets(lines[num - 1], MAX_LENGTH, stdin);

    int len = strlen(lines[num - 1]);
    if (len > 0 && lines[num-1][len-1] == '\n')
        lines[num - 1][len - 1] = '\0';

    printf("Line updated!\n");
}

void deleteLine() {
    displayText();
    if (lineCount == 0) return;

    int num;
    printf("Delete which line? ");
    scanf("%d", &num);
    getchar();

    if (num < 1 || num > lineCount) {
        printf("Invalid line number.\n");
        return;
    }

    // shift all lines after 'num' up by one
    int i;
    for (i = num - 1; i < lineCount - 1; i++) {
        strcpy(lines[i], lines[i + 1]);
    }
    lineCount--;
    printf("Line deleted!\n");
}

void saveToFile() {
    char filename[50];
    printf("Save as (e.g. notes.txt): ");
    fgets(filename, 50, stdin);

    // remove newline from filename too
    int len = strlen(filename);
    if (len > 0 && filename[len-1] == '\n')
        filename[len-1] = '\0';

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: could not open file.\n");
        return;
    }

    int i;
    for (i = 0; i < lineCount; i++) {
        fprintf(fp, "%s\n", lines[i]);
    }

    fclose(fp);
    printf("Saved to '%s'!\n", filename);
}

int main() {
    int choice;

    printf("=== Simple Text Editor ===\n");

    while (1) {
        printf("\n1=Add  2=View  3=Edit  ");
        printf("4=Delete  5=Save  0=Quit\n");
        printf("Choice: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: addLine();    break;
            case 2: displayText(); break;
            case 3: editLine();   break;
            case 4: deleteLine(); break;
            case 5: saveToFile(); break;
            case 0:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }
}