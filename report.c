#include "quiz.h"

/* Display examination result */

void displayResult(
    const struct ExamResult *result)
{
    if (result == NULL)
        return;

    printf("\n========== EXAM RESULT ==========\n");

    printf("Register number : %d\n",
           result->regNo);

    printf("Student name    : %s\n",
           result->name);

    printf("Score           : %d / %d\n",
           result->score,
           result->total);

    printf("Percentage      : %.2f%%\n",
           result->percent);

    printf("Grade           : %c\n",
           result->grade);

    printf("Status          : %s\n",

        result->percent >= (float)passMark
            ? "PASS" : "FAIL"
    );

    printf("=================================\n");
}


/* Save examination result */

void saveResult(
    const struct ExamResult *result)
{
    FILE *fp = fopen(RESULT_FILE, "a");

    if (fp == NULL) {

        printf("Error opening result file.\n");
        return;
    }

    fprintf(fp, "%d|%s|%d|%d|%.2f|%c\n",

            result->regNo,
            result->name,
            result->score,
            result->total,
            result->percent,
            result->grade
    );

    fclose(fp);

    printf("Result saved to %s.\n", RESULT_FILE);
}


/* Load examination results */

int loadResults(
    struct ExamResult *results,
    int maxCount)
{
    FILE *fp = fopen(RESULT_FILE, "r");

    int count = 0;

    if (fp == NULL)
        return 0;

    while (count < maxCount) {

        struct ExamResult *r = &results[count];

        int fields = fscanf(
            fp,
            "%d|%49[^|]|%d|%d|%f|%c\n",

            &r->regNo,
            r->name,
            &r->score,
            &r->total,
            &r->percent,
            &r->grade
        );

        if (fields != 6)
            break;

        count++;
    }

    fclose(fp);

    return count;
}


/* Identify examination topper */

void findTopper(void)
{
    struct ExamResult results[MAX_RESULTS];

    int count = loadResults(
        results, MAX_RESULTS);

    int topper = 0;

    int i;

    if (count == 0) {

        printf("No results are available yet.\n");
        return;
    }

    for (i = 1; i < count; i++) {

        if (results[i].percent >
            results[topper].percent) {

            topper = i;
        }
    }

    printf("\n--- TOPPER ---\n");

    displayResult(&results[topper]);
}
