# Online Examination and Quiz Management System

## 1. Problem Statement

The Online Examination and Quiz Management System is a menu-driven C application developed to simplify the examination process.

The system allows administrators to add questions, students to attend examinations, automatically evaluates answers, calculates scores and grades, and generates examination reports.

## 2. Features

- Admin question management.
- Multiple Choice Questions (MCQ).
- True/False questions.
- Student registration details.
- Automatic answer evaluation.
- Automatic score calculation.
- Negative marking.
- Percentage and grade calculation.
- Review of incorrect answers.
- File-based question storage.
- File-based result storage.
- Examination topper identification.

## 3. Unique Feature

The main unique feature is the negative marking system.

- Correct answer: +4 marks.
- Wrong answer: -1 mark.
- Skipped answer: 0 marks.

The system also provides automatic letter grading and a review of incorrect answers after the examination.

## 4. Concepts Used

| C Concept | Implementation |
|---|---|
| Arrays | Question and result records |
| Functions | Separate functions for each operation |
| Pointers | Passing arrays and structures |
| Structures | Question, Student, ExamResult |
| Union | AnswerValue |
| File Handling | questions.txt and results.txt |
| auto | Local score variable |
| register | Loop counter |
| static | Examination attempt counter |
| extern | Shared examination settings |

## 5. How to Compile and Run

Compile using GCC:

```bash
gcc -Wall -Wextra -std=c99 *.c -o quiz
```

Run:

```bash
./quiz
```

On Windows, execute:

```bash
quiz.exe
```

## 6. Module Split

**Integrator**
- quiz.h
- config.c
- main.c

**Module 1 – Question Bank Management**
- question_bank.c
- addQuestion()
- listQuestions()
- saveQuestions()
- loadQuestions()

**Module 2 – Examination Management**
- exam.c
- displayQuestion()
- collectStudent()
- startExam()

**Module 3 – Answer Evaluation**
- evaluate.c
- evaluateAnswer()
- calculateScore()
- demoUnion()

**Module 4 – Result Management**
- report.c
- displayResult()
- saveResult()
- loadResults()
- findTopper()

## 7. Conclusion

The Online Examination and Quiz Management System provides a simple and efficient way to conduct examinations using C programming.

It demonstrates important programming concepts such as arrays, functions, pointers, structures, unions, file handling and storage classes.

The system reduces manual evaluation work and provides accurate examination results.
