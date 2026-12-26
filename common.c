#include "common.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int read_int(const char *prompt)
{
    char line[100], extra;
    int value;

    for (;;) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nInput ended.\n");
            exit(EXIT_SUCCESS);
        }
        if (sscanf(line, " %d %c", &value, &extra) == 1)
            return value;
        printf("Invalid input. Enter a whole number.\n");
    }
}

void read_text(const char *prompt, char *buffer, int size)
{
    int ch;
    for (;;) {
        printf("%s", prompt);
        if (fgets(buffer, size, stdin) == NULL) {
            printf("\nInput ended.\n");
            exit(EXIT_SUCCESS);
        }
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        } else {
            while ((ch = getchar()) != '\n' && ch != EOF) { }
        }
        if (buffer[0] != '\0')
            return;
        printf("This field cannot be empty.\n");
    }
}

void pause_screen(void)
{
    char line[8];
    printf("\nPress Enter to continue...");
    if (fgets(line, sizeof(line), stdin) == NULL)
        return;
}

void print_date(time_t date)
{
    char buffer[20];
    struct tm *info;

    if (date == (time_t)0) {
        printf("%-12s", "Not returned");
        return;
    }
    info = localtime(&date);
    if (info != NULL) {
        strftime(buffer, sizeof(buffer), "%Y-%m-%d", info);
        printf("%-12s", buffer);
    } else {
        printf("%-12s", "Unknown");
    }
}

time_t add_days(time_t date, int days)
{
    struct tm *info = localtime(&date);
    struct tm copy;

    if (info == NULL)
        return date;
    copy = *info;
    copy.tm_mday += days;
    copy.tm_isdst = -1;
    return mktime(&copy);
}

int days_late(time_t due, time_t returned)
{
    double seconds = difftime(returned, due);
    if (seconds <= 0)
        return 0;
    return (int)((seconds + 86399.0) / 86400.0);
}
