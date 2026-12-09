#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    /* Exactly 64 symbols: each has the same number of possible byte values. */
    const char alphabet[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
    char line[128], password[129], *end;
    long length;
    FILE *random_source;

    puts("PASSWORD GENERATOR");
    puts("Uses operating-system randomness on Linux and macOS.");
    for (;;) {
        printf("Password length (12-128): ");
        fflush(stdout);
        if (!fgets(line, sizeof line, stdin)) {
            puts("\nInput closed.");
            return EXIT_FAILURE;
        }
        if (!strchr(line, '\n') && !feof(stdin)) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            puts("Input too long.");
            continue;
        }
        errno = 0;
        length = strtol(line, &end, 10);
        if (end == line) {
            puts("Enter a whole number from 12 to 128.");
            continue;
        }
        while (isspace((unsigned char)*end)) end++;
        if (errno == ERANGE || *end || length < 12 || length > 128) {
            puts("Enter a whole number from 12 to 128.");
            continue;
        }
        break;
    }

    random_source = fopen("/dev/urandom", "rb");
    if (!random_source) {
        fputs("Cannot open OS randomness; no password generated.\n", stderr);
        return EXIT_FAILURE;
    }
    for (long i = 0; i < length; i++) {
        int byte = fgetc(random_source);
        if (byte == EOF) {
            fputs("Cannot read OS randomness; no password generated.\n", stderr);
            fclose(random_source);
            return EXIT_FAILURE;
        }
        password[i] = alphabet[(unsigned int)byte % (sizeof alphabet - 1)];
    }
    fclose(random_source);
    password[length] = '\0';
    printf("\nGenerated password: %s\n", password);
    puts("Visible in this terminal. Do not share screenshots or commit it.");
    puts("For everyday accounts, prefer a trusted password manager.");
    return EXIT_SUCCESS;
}
