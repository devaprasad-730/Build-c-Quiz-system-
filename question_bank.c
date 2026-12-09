#include "quiz.h"
#include <string.h>

/* Save the complete question array. The final integer stores either the
   zero-based MCQ key or 1 (True) / 0 (False) for a True/False question. */
void saveQuestions(const struct Question *questions, int count)
{
    FILE *fp = fopen(QUESTION_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("Error: cannot open %s for writing.\n", QUESTION_FILE);
        return;
    }

    for (i = 0; i < count; i++) {
        int keyCode;
        if (questions[i].type == MCQ) {
            keyCode = questions[i].key.option;
        } else {
            keyCode = (questions[i].key.tf == 'T') ? 1 : 0;
        }

        fprintf(fp, "%d|%d|%s|%s|%s|%s|%s|%d\n",
                questions[i].id, (int)questions[i].type,
                questions[i].text,
                questions[i].options[0][0] ? questions[i].options[0] : "-",
                questions[i].options[1][0] ? questions[i].options[1] : "-",
                questions[i].options[2][0] ? questions[i].options[2] : "-",
                questions[i].options[3][0] ? questions[i].options[3] : "-",
                keyCode);
    }
    fclose(fp);
    printf("Questions saved successfully.\n");
}

/* Load records into the array supplied by the caller. The pointer lets this
   function fill the caller's array without returning a large array. */
int loadQuestions(struct Question *questions, int maxCount)
{
    FILE *fp = fopen(QUESTION_FILE, "r");
    int count = 0;

    if (fp == NULL) {
        return 0; /* The file does not exist yet. */
    }

    while (count < maxCount) {
        struct Question *q = &questions[count];
        int typeValue;
        int keyCode;
        int fields = fscanf(fp,
            "%d|%d|%199[^|]|%79[^|]|%79[^|]|%79[^|]|%79[^|]|%d\n",
            &q->id, &typeValue, q->text, q->options[0],
            q->options[1], q->options[2], q->options[3], &keyCode);

        if (fields != 8) {
            break;
        }
        if (typeValue == MCQ || typeValue == TRUE_FALSE) {
            int optionIndex;
            q->type = (enum QType)typeValue;
            for (optionIndex = 0; optionIndex < 4; optionIndex++) {
                if (strcmp(q->options[optionIndex], "-") == 0) {
                    q->options[optionIndex][0] = '\0';
                }
            }
            if (q->type == MCQ) {
                q->key.option = keyCode;
            } else {
                q->key.tf = (keyCode == 1) ? 'T' : 'F';
            }
            count++;
        }
    }
    fclose(fp);
    return count;
}

void addQuestion(void)
{
    struct Question questions[MAX_QUESTIONS];
    struct Question *q;
    int count = loadQuestions(questions, MAX_QUESTIONS);
    int choice;
    int i;

    if (count >= MAX_QUESTIONS) {
        printf("Question bank is full.\n");
        return;
    }

    q = &questions[count]; /* Pointer used to update one structure record. */
    q->id = (count == 0) ? 1 : questions[count - 1].id + 1;
    readLine("Enter question: ", q->text, (int)sizeof(q->text));

    if (!readInt("Type (1-MCQ, 2-True/False): ", &choice)) {
        printf("Invalid input. Question not added.\n");
        return;
    }

    if (choice == 1) {
        q->type = MCQ;
        for (i = 0; i < 4; i++) {
            char prompt[40];
            snprintf(prompt, sizeof(prompt), "Enter option %d: ", i + 1);
            readLine(prompt, q->options[i], (int)sizeof(q->options[i]));
        }
        do {
            if (!readInt("Correct option (1-4): ", &choice)) {
                printf("Enter a number from 1 to 4.\n");
                choice = 0;
            }
        } while (choice < 1 || choice > 4);
        q->key.option = choice - 1;
    } else if (choice == 2) {
        char correctAnswer[10];
        q->type = TRUE_FALSE;
        for (i = 0; i < 4; i++) {
            q->options[i][0] = '\0';
        }
        do {
            readLine("Correct answer (T/F): ", correctAnswer,
                     (int)sizeof(correctAnswer));
            choice = correctAnswer[0];
            if (choice >= 'a' && choice <= 'z') {
                choice -= ('a' - 'A');
            }
            if (choice != 'T' && choice != 'F') {
                printf("Please enter T or F.\n");
            }
        } while (choice != 'T' && choice != 'F');
        q->key.tf = (char)choice;
    } else {
        printf("Invalid question type. Question not added.\n");
        return;
    }

    count++;
    saveQuestions(questions, count);
}

void listQuestions(void)
{
    struct Question questions[MAX_QUESTIONS];
    int count = loadQuestions(questions, MAX_QUESTIONS);
    int i;

    if (count == 0) {
        printf("No questions available.\n");
        return;
    }

    printf("\n--- QUESTION BANK (%d questions) ---\n", count);
    for (i = 0; i < count; i++) {
        printf("%d. %s [%s]\n", questions[i].id, questions[i].text,
               questions[i].type == MCQ ? "MCQ" : "True/False");
    }
}
