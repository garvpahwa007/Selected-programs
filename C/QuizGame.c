#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Question {
    const char *text;
    const char *choices[4];
    char answer;
    const char *explanation;
};

static int read_answer(char *answer)
{
    char line[128];
    for (;;) {
        char *p;
        printf("Your answer (A-D, Q to quit): ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) return 0;
        if (!strchr(line, '\n') && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            puts("Enter just one letter.");
            continue;
        }
        p = line;
        while (isspace((unsigned char)*p)) p++;
        if (*p) {
            int choice = toupper((unsigned char)*p++);
            while (isspace((unsigned char)*p)) p++;
            if (!*p && (choice == 'Q' || (choice >= 'A' && choice <= 'D'))) {
                *answer = (char)choice;
                return 1;
            }
        }
        puts("Please choose A, B, C, D, or Q.");
    }
}

int main(void)
{
    const struct Question questions[] = {
        {"Which header declares printf?",
         {"stdlib.h", "stdio.h", "string.h", "time.h"}, 'B',
         "stdio.h declares standard input/output functions."},
        {"What is the index of the first array element in C?",
         {"0", "1", "-1", "It depends on the array"}, 'A',
         "C arrays use zero-based indexing."},
        {"Which operator gives the remainder of integer division?",
         {"/", "*", "%", "&"}, 'C',
         "The % operator computes the integer remainder."},
        {"Which loop always executes its body at least once?",
         {"for", "while", "Neither", "do-while"}, 'D',
         "A do-while loop checks its condition after executing its body."},
        {"Which function releases dynamically allocated memory?",
         {"malloc", "free", "sizeof", "fopen"}, 'B',
         "free releases memory allocated by malloc, calloc, or realloc."}
    };
    const size_t count = sizeof questions / sizeof questions[0];
    size_t attempted = 0, score = 0;

    puts("C QUIZ GAME - 5 questions, 1 point each");
    for (size_t i = 0; i < count; i++) {
        char answer;
        printf("\nQuestion %zu: %s\n", i + 1, questions[i].text);
        for (int j = 0; j < 4; j++) {
            printf("%c. %s\n", 'A' + j, questions[i].choices[j]);
        }
        if (!read_answer(&answer) || answer == 'Q') {
            puts("\nQuiz ended early.");
            break;
        }
        attempted++;
        if (answer == questions[i].answer) {
            puts("Correct!");
            score++;
        } else {
            printf("Not quite. Correct answer: %c\n", questions[i].answer);
        }
        puts(questions[i].explanation);
    }
    printf("\nFinal score: %zu/%zu\n", score, count);
    printf("Questions attempted: %zu/%zu\n", attempted, count);
    if (attempted) {
        printf("Accuracy on attempted questions: %.1f%%\n", 100.0 * score / attempted);
    }
    return EXIT_SUCCESS;
}
