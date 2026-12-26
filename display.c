#include "display.h"
#include "common.h"
#include "book.h"
#include <stdio.h>

void view_all_books(void)
{
    int i;

    if (book_count == 0) {
        printf("No books found.\n");
        return;
    }

    printf("\n%-8s %-30s %-24s %-8s\n",
           "Book ID", "Title", "Author", "Available");
    printf("--------------------------------------------------------------------------\n");
    for (i = 0; i < book_count; i++) {
        printf("%-8d %-30.30s %-24.24s %-8d\n",
               books[i].id, books[i].title, books[i].author,
               books[i].quantity);
    }
}

void list_issued_books(void)
{
    int i;

    if (issue_count == 0) {
        printf("No issue records found.\n");
        return;
    }

    printf("\nISSUED BOOKS / ISSUE HISTORY\n");
    printf("%-7s %-7s %-18s %-7s %-16s %-12s %-12s %-12s %-9s\n",
           "IssueID", "BookID", "Title", "UserID", "User Name",
           "Issue Date", "Due Date", "Return Date", "Fine");
    printf("---------------------------------------------------------------------------------------------------------------\n");

    for (i = 0; i < issue_count; i++) {
        int bi = find_book_index_by_id(issues[i].book_id);
        const char *title = (bi >= 0) ? books[bi].title : "(book removed)";

        printf("%-7d %-7d %-18.18s %-7d %-16.16s ",
               issues[i].issue_id, issues[i].book_id, title,
               issues[i].user_id, issues[i].user_name);
        print_date(issues[i].issue_date);
        printf(" ");
        print_date(issues[i].due_date);
        printf(" ");
        print_date(issues[i].return_date);
        printf(" Rs.%-6.2f %s\n", issues[i].fine_amount,
               issues[i].returned ? "Returned" : "Issued");
    }
}
