#include "quiz.h"
#include <stdio.h>

/* scanf is used only for numeric menu/input values. This function consumes
   the rest of that input line so the next fgets starts on a fresh line. */
void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard remaining characters. */
    }
}

int readInt(const char *prompt, int *value)
{
    int status;
    printf("%s", prompt);
    status = scanf("%d", value);
    clearInputBuffer();
    return status == 1;
}

void readLine(const char *prompt, char *buffer, int size)
{
    size_t length;
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }
    length = 0;
    while (buffer[length] != '\0') {
        length++;
    }
    if (length > 0 && buffer[length - 1] == '\n') {
        buffer[length - 1] = '\0'; /* Strip trailing newline. */
    }
}

int main(void)
{
    int choice;
    do {
        printf("\n========================================\n");
        printf(" ONLINE EXAMINATION AND QUIZ MANAGEMENT\n");
        printf("========================================\n");
        printf("1. Admin - Add Question\n");
        printf("2. Take Exam\n");
        printf("3. View Results\n");
        printf("4. Topper\n");
        printf("5. Show Union Demo\n");
        printf("0. Exit\n");

        if (!readInt("Enter choice: ", &choice)) {
            printf("Please enter a valid menu number.\n");
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1:
                addQuestion();
                break;
            case 2:
                startExam();
                break;
            case 3: {
                struct ExamResult results[MAX_RESULTS];
                int count = loadResults(results, MAX_RESULTS);
                int i;
                if (count == 0) {
                    printf("No results found.\n");
                } else {
                    for (i = 0; i < count; i++) {
                        displayResult(&results[i]);
                    }
                }
                break;
            }
            case 4:
                findTopper();
                break;
            case 5:
                demoUnion();
                break;
            case 0:
                printf("Thank you. Exiting the system.\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);

    return 0;
}
