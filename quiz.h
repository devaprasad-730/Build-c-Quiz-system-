#ifndef QUIZ_H
#define QUIZ_H

#include <stdio.h>

#define MAX_QUESTIONS 100
#define MAX_RESULTS 500
#define QUESTION_FILE "questions.txt"
#define RESULT_FILE "results.txt"

enum QType { MCQ, TRUE_FALSE };

/* A union stores only one answer format at a time. The Question.type tag
   tells the program whether key.option or key.tf is currently active. */
union AnswerValue {
    int option;
    char tf;
};

struct Question {
    int id;
    char text[200];
    enum QType type;
    char options[4][80];
    union AnswerValue key;
};

struct Student {
    int regNo;
    char name[50];
    char dept[20];
};

struct ExamResult {
    int regNo;
    char name[50];
    int score;
    int total;
    float percent;
    char grade;
};

/* These settings are defined once in config.c and shared using extern. */
extern int passMark;
extern int correctMarks;
extern int wrongMarks;

/* Common input helpers. readInt uses scanf and clears its input line;
   readLine uses fgets and removes the trailing newline. */
int readInt(const char *prompt, int *value);
void clearInputBuffer(void);
void readLine(const char *prompt, char *buffer, int size);

/* question_bank.c */
void addQuestion(void);
void listQuestions(void);
void saveQuestions(const struct Question *questions, int count);
int loadQuestions(struct Question *questions, int maxCount);

/* exam.c */
void displayQuestion(const struct Question *question, int number);
void collectStudent(struct Student *student);
void startExam(void);

/* evaluate.c */
int evaluateAnswer(const struct Question *question,
                   const union AnswerValue *answer);
int calculateScore(const struct Question *questions,
                   const union AnswerValue *answers, int count);
void demoUnion(void);

/* report.c */
void displayResult(const struct ExamResult *result);
void saveResult(const struct ExamResult *result);
int loadResults(struct ExamResult *results, int maxCount);
void findTopper(void);

#endif
