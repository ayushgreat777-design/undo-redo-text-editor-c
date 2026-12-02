#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HISTORY 50   // Maximum number of undo/redo states
#define MAX_TEXT_LEN 256 // Maximum length of document text

// Stack structure to hold document snapshots
typedef struct {
    char states[MAX_HISTORY][MAX_TEXT_LEN];
    int top;
} Stack;

// Initialize an empty stack
void initStack(Stack *s) {
    s->top = -1;
}

int isEmpty(Stack *s) {
    return s->top == -1;
}

int isFull(Stack *s) {
    return s->top == MAX_HISTORY - 1;
}

// Push a document state onto the stack
void push(Stack *s, const char *text) {
    int i;
    if (isFull(s)) {
        // Shift elements down to drop oldest history if full
        for (i = 0; i < MAX_HISTORY - 1; i++) {
            strcpy(s->states[i], s->states[i + 1]);
        }
        strcpy(s->states[MAX_HISTORY - 1], text);
        return;
    }
    s->top++;
    strcpy(s->states[s->top], text);
}

// Pop the top document state from the stack
int pop(Stack *s, char *dest) {
    if (isEmpty(s)) {
        return 0; // Failure: stack is empty
    }
    strcpy(dest, s->states[s->top]);
    s->top--;
    return 1; // Success
}

// Clear the stack (used when a new edit invalidates redo history)
void clearStack(Stack *s) {
    s->top = -1;
}

// Display current document and stack contents
void displayStatus(const char *currentText, Stack *undoStack, Stack *redoStack) {
    int i;
    printf("\n========================================\n");
    printf("CURRENT DOCUMENT: \"%s\"\n", currentText);
    printf("----------------------------------------\n");

    printf("Undo Stack (%d): [ ", undoStack->top + 1);
    for (i = 0; i <= undoStack->top; i++) {
        printf("\"%s\" ", undoStack->states[i]);
    }
    printf("]\n");

    printf("Redo Stack (%d): [ ", redoStack->top + 1);
    for (i = 0; i <= redoStack->top; i++) {
        printf("\"%s\" ", redoStack->states[i]);
    }
    printf("]\n");
    printf("========================================\n");
}

int main() {
    Stack undoStack, redoStack;
    char currentText[MAX_TEXT_LEN] = "";
    char inputBuffer[MAX_TEXT_LEN];
    int choice;

    initStack(&undoStack);
    initStack(&redoStack);

    while (1) {
        displayStatus(currentText, &undoStack, &redoStack);
        printf("\n1. Append Text\n");
        printf("2. Undo\n");
        printf("3. Redo\n");
        printf("4. Clear Document\n");
        printf("5. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            // Clear invalid non-integer input
            while (getchar() != '\n');
            printf("Invalid input. Please enter a number.\n");
            continue;
        }
        getchar(); // Consume trailing newline

        switch (choice) {
            case 1:
                printf("Enter text to append: ");
                if (fgets(inputBuffer, sizeof(inputBuffer), stdin)) {
                    // Strip trailing newline
                    inputBuffer[strcspn(inputBuffer, "\n")] = '\0';

                    if (strlen(currentText) + strlen(inputBuffer) >= MAX_TEXT_LEN) {
                        printf("Error: Text exceeds maximum document length!\n");
                        break;
                    }

                    // 1. Save current state to Undo stack
                    push(&undoStack, currentText);
                    // 2. Modify current text
                    strcat(currentText, inputBuffer);
                    // 3. Clear Redo stack on new edit
                    clearStack(&redoStack);
                }
                break;

            case 2:
                if (isEmpty(&undoStack)) {
                    printf("\n[!] Nothing to undo.\n");
                } else {
                    // 1. Save current state to Redo stack
                    push(&redoStack, currentText);
                    // 2. Restore previous state from Undo stack
                    pop(&undoStack, currentText);
                    printf("\n[OK] Undo performed.\n");
                }
                break;

            case 3:
                if (isEmpty(&redoStack)) {
                    printf("\n[!] Nothing to redo.\n");
                } else {
                    // 1. Save current state back to Undo stack
                    push(&undoStack, currentText);
                    // 2. Restore state from Redo stack
                    pop(&redoStack, currentText);
                    printf("\n[OK] Redo performed.\n");
                }
                break;

            case 4:
                if (strlen(currentText) > 0) {
                    push(&undoStack, currentText);
                    currentText[0] = '\0';
                    clearStack(&redoStack);
                    printf("\n[OK] Document cleared.\n");
                } else {
                    printf("\n[!] Document is already empty.\n");
                }
                break;

            case 5:
                printf("Exiting editor.\n");
                return 0;

            default:
                printf("\n[!] Invalid option. Try again.\n");
        }
    }

    return 0;
}
