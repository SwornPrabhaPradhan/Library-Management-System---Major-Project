#include "issue.h"
#include "common.h"
#include "book.h"
#include "file.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

static int find_active_issue(int book_id, int user_id)
{
    int i;
    for (i = issue_count - 1; i >= 0; i--) {
        if (issues[i].book_id == book_id &&
            issues[i].user_id == user_id &&
            !issues[i].returned)
            return i;
    }
    return -1;
}

void issue_book(void)
{
    Issue record;
    int book_id, index;

    if (issue_count >= MAX_ISSUES) {
        printf("Issue record storage is full.\n");
        return;
    }

    book_id = read_int("Enter Book ID to issue: ");
    index = find_book_index_by_id(book_id);

    if (index == -1) {
        printf("Book not found.\n");
        return;
    }
    if (books[index].quantity <= 0) {
        printf("No copies are currently available.\n");
        return;
    }

    record.user_id = read_int("Enter User ID: ");
    if (record.user_id <= 0) {
        printf("User ID must be positive.\n");
        return;
    }
    read_text("Enter User Name: ", record.user_name, USER_NAME_LEN);

    record.issue_id = next_issue_id++;
    record.book_id = book_id;
    record.issue_date = time(NULL);
    record.due_date = add_days(record.issue_date, LOAN_DAYS);
    record.return_date = (time_t)0;
    record.fine_amount = 0.0;
    record.returned = 0;

    issues[issue_count++] = record;
    books[index].quantity--;

    if (save_data()) {
        printf("\nBook issued successfully.\nIssue ID: %d\n", record.issue_id);
        printf("Issue Date: ");
        print_date(record.issue_date);
        printf("\nDue Date:   ");
        print_date(record.due_date);
        printf("\n");
    }
}

void return_book(void)
{
    int book_id = read_int("Enter Book ID: ");
    int user_id = read_int("Enter User ID: ");
    int issue_index = find_active_issue(book_id, user_id);
    int book_index;
    time_t returned;
    int late_days;
    double fine;

    if (issue_index == -1) {
        printf("No active issue record found for these IDs.\n");
        return;
    }

    book_index = find_book_index_by_id(book_id);
    if (book_index == -1) {
        printf("Book record not found. Return cannot be completed.\n");
        return;
    }

    returned = time(NULL);
    late_days = days_late(issues[issue_index].due_date, returned);
    fine = late_days * FINE_PER_DAY;

    issues[issue_index].return_date = returned;
    issues[issue_index].fine_amount = fine;
    issues[issue_index].returned = 1;
    books[book_index].quantity++;

    if (save_data()) {
        printf("\nBook returned successfully.\nReturn Date: ");
        print_date(returned);
        printf("\nLate Days: %d\nFine Amount: Rs. %.2f\n", late_days, fine);
    }
}
