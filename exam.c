#include "quiz.h"
#include <string.h>

void displayQuestion(const struct Question *question, int number)
{
    int i;
    printf("\nQuestion %d: %s\n", number, question->text);
    if (question->type == MCQ) {
        for (i = 0; i < 4; i++) {
            printf("  %d. %s\n", i + 1, question->options[i]);
        }
    } else {
        printf("  T. True\n  F. False\n");
    }
}

/* The Student pointer allows this function to fill the caller's record. */
void collectStudent(struct Student *student)
{
    if (student == NULL) {
        return;
    }
    if (!readInt("Register number: ", &student->regNo)) {
        student->regNo = -1;
        return;
    }
    readLine("Student name: ", student->name, (int)sizeof(student->name));
    readLine("Department: ", student->dept, (int)sizeof(student->dept));
}

void startExam(void)
{
    struct Question questions[MAX_QUESTIONS]; /* Array of Question records. */
    union AnswerValue answers[MAX_QUESTIONS]; /* Array holding student answers. */
    struct Student student;
    struct ExamResult result;
    int count = loadQuestions(questions, MAX_QUESTIONS);
    int choice;
    int i;
    static int attemptCount = 0; /* Retains its value between function calls. */

    if (count == 0) {
        printf("No questions found. Ask the admin to add questions first.\n");
        return;
    }

    attemptCount++;
    printf("\n--- STUDENT EXAM (Attempt %d in this program run) ---\n", attemptCount);
    collectStudent(&student);
    if (student.regNo < 0) {
        printf("Invalid register number.\n");
        return;
    }

    for (i = 0; i < count; i++) {
        displayQuestion(&questions[i], i + 1);
        if (questions[i].type == MCQ) {
            do {
                if (!readInt("Your option (1-4, 0 to skip): ", &choice)) {
                    choice = -1;
                }
                if (choice < 0 || choice > 4) {
                    printf("Enter 0, 1, 2, 3 or 4.\n");
                }
            } while (choice < 0 || choice > 4);
            answers[i].option = (choice == 0) ? -1 : choice - 1;
        } else {
            char response[10];
            readLine("Your answer (T/F, or 0 to skip): ", response,
                     (int)sizeof(response));
            if (response[0] >= 'a' && response[0] <= 'z') {
                response[0] = (char)(response[0] - ('a' - 'A'));
            }
            while (response[0] != 'T' && response[0] != 'F' &&
                   response[0] != '0') {
                readLine("Enter T, F or 0 to skip: ", response,
                         (int)sizeof(response));
                if (response[0] >= 'a' && response[0] <= 'z') {
                    response[0] = (char)(response[0] - ('a' - 'A'));
                }
            }
            answers[i].tf = (response[0] == '0') ? '\0' : response[0];
        }
    }

    result.regNo = student.regNo;
    strcpy(result.name, student.name);
    result.score = calculateScore(questions, answers, count);
    result.total = count * correctMarks;
    result.percent = (result.total > 0)
        ? ((float)result.score / (float)result.total) * 100.0f : 0.0f;
    if (result.percent < 0.0f) {
        result.percent = 0.0f;
    }
    if (result.percent > 100.0f) {
        result.percent = 100.0f;
    }

    if (result.percent >= 90.0f) {
        result.grade = 'A';
    } else if (result.percent >= 75.0f) {
        result.grade = 'B';
    } else if (result.percent >= (float)passMark) {
        result.grade = 'C';
    } else {
        result.grade = 'F';
    }

    printf("\n--- REVIEW: WRONG OR SKIPPED ANSWERS ---\n");
    {
        int wrongCount = 0;
        /* register is used as a loop-counter hint for repeated review access. */
        for (register int r = 0; r < count; r++) {
            if (!evaluateAnswer(&questions[r], &answers[r])) {
                wrongCount++;
                displayQuestion(&questions[r], r + 1);
                if (questions[r].type == MCQ) {
                    printf("Your answer: %s | Correct answer: %s\n",
                        answers[r].option < 0 ? "Skipped" :
                        questions[r].options[answers[r].option],
                        questions[r].options[questions[r].key.option]);
                } else {
                    printf("Your answer: %s | Correct answer: %c\n",
                        answers[r].tf == '\0' ? "Skipped" :
                        (answers[r].tf == 'T' ? "True" : "False"),
                        questions[r].key.tf);
                }
            }
        }
        if (wrongCount == 0) {
            printf("Excellent: all answers are correct.\n");
        }
    }

    displayResult(&result);
    saveResult(&result);
}
