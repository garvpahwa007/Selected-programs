#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Money is entered in paise so all calculations stay exact. */
static int read_integer(const char *prompt, long min, long max, long *value)
{
    char line[128];
    for (;;) {
        char *end;
        long number;
        printf("%s", prompt);
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) {
            puts("\nInput closed.");
            return 0;
        }
        if (!strchr(line, '\n') && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            puts("Input too long.");
            continue;
        }
        errno = 0;
        number = strtol(line, &end, 10);
        if (end == line) {
            puts("Enter a whole number.");
            continue;
        }
        while (isspace((unsigned char)*end)) end++;
        if (errno == ERANGE || *end || number < min || number > max) {
            printf("Enter a whole number from %ld to %ld.\n", min, max);
            continue;
        }
        *value = number;
        return 1;
    }
}

static void print_money(long long paise)
{
    printf("Rs %lld.%02lld", paise / 100, paise % 100);
}

int main(void)
{
    long bill, people, tip_percent;
    long long tip, total, share, extra;

    puts("EXPENSE SPLITTER");
    puts("Enter the bill in paise: Rs 250.50 = 25050 paise.");
    if (!read_integer("Bill (0-100000000 paise): ", 0, 100000000L, &bill) ||
        !read_integer("People (1-1000): ", 1, 1000, &people) ||
        !read_integer("Tip percentage (0-100): ", 0, 100, &tip_percent)) {
        return EXIT_FAILURE;
    }

    /* Round the tip to the nearest paise, with half a paise rounded up. */
    tip = ((long long)bill * tip_percent + 50) / 100;
    total = bill + tip;
    share = total / people;
    extra = total % people;

    printf("\nTip: ");
    print_money(tip);
    printf("\nTotal: ");
    print_money(total);
    printf("\nEach person pays: ");
    print_money(share);
    if (extra) {
        printf("\nGive %lld person(s) an extra 1 paise to pay.\n", extra);
    } else {
        puts("\nThe bill splits evenly.");
    }
    return EXIT_SUCCESS;
}
