#include "quiz.h"
#include <stddef.h>

int evaluateAnswer(const struct Question *question,
                   const union AnswerValue *answer)
{
    if (question == NULL || answer == NULL) {
        return 0;
    }

    /* The QType tag selects the matching union member. */
    if (question->type == MCQ) {
        return answer->option >= 0 &&
               answer->option == question->key.option;
    }
    return answer->tf != '\0' && answer->tf == question->key.tf;
}

int calculateScore(const struct Question *questions,
                   const union AnswerValue *answers, int count)
{
    auto int score = 0; /* auto explicitly demonstrates an ordinary local. */
    int i;

    for (i = 0; i < count; i++) {
        if (evaluateAnswer(&questions[i], &answers[i])) {
            score += correctMarks;
        } else {
            int attempted = (questions[i].type == MCQ)
                ? answers[i].option >= 0 : answers[i].tf != '\0';
            if (attempted) {
                score -= wrongMarks; /* Negative marking for wrong attempts. */
            }
            /* A skipped answer receives zero: no positive or negative marks. */
        }
    }
    return score;
}

void demoUnion(void)
{
    union AnswerValue answer;
    printf("\n--- UNION SHARED-MEMORY DEMO ---\n");
    printf("Size of union AnswerValue: %lu bytes\n",
           (unsigned long)sizeof(answer));
    printf("Address of union:       %p\n", (void *)&answer);
    printf("Address of option:      %p\n", (void *)&answer.option);
    printf("Address of tf:          %p\n", (void *)&answer.tf);
    printf("All member addresses are the same because union members share memory.\n");

    answer.option = 3;
    printf("After writing option = 3, option is %d.\n", answer.option);
    answer.tf = 'T';
    printf("After writing tf = 'T', tf is %c; the previous option value is no\n",
           answer.tf);
    printf("longer meaningful because the union's active member has changed.\n");
}
