#ifndef COMMON_H
#define COMMON_H

#include <time.h>

#define MAX_BOOKS 1000
#define MAX_ISSUES 5000
#define TITLE_LEN 100
#define AUTHOR_LEN 80
#define USER_NAME_LEN 80
#define BOOK_FILE "books.dat"
#define ISSUE_FILE "issues.dat"
#define LOAN_DAYS 7
#define FINE_PER_DAY 5.0

typedef struct {
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    int quantity; /* Available copies */
} Book;

typedef struct {
    int issue_id;
    int book_id;
    int user_id;
    char user_name[USER_NAME_LEN];
    time_t issue_date;
    time_t due_date;
    time_t return_date; /* 0 means not returned */
    double fine_amount;
    int returned;
} Issue;

extern Book books[MAX_BOOKS];
extern Issue issues[MAX_ISSUES];
extern int book_count;
extern int issue_count;
extern int next_issue_id;

int read_int(const char *prompt);
void read_text(const char *prompt, char *buffer, int size);
void pause_screen(void);
void print_date(time_t date);
time_t add_days(time_t date, int days);
int days_late(time_t due, time_t returned);

#endif
