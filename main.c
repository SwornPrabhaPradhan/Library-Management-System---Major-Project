#include "common.h"
#include "book.h"
#include "issue.h"
#include "search.h"
#include "display.h"
#include "file.h"
#include <stdio.h>
#include <stdlib.h>

/* Global records shared by the project modules. */
Book books[MAX_BOOKS];
Issue issues[MAX_ISSUES];
int book_count = 0;
int issue_count = 0;
int next_issue_id = 1;

static void show_menu(void)
{
    printf("\n========================================\n");
    printf("       LIBRARY MANAGEMENT SYSTEM\n");
    printf("========================================\n");
    printf("1.  Add New Book\n");
    printf("2.  Update Book Details\n");
    printf("3.  Remove Book\n");
    printf("4.  Search Book\n");
    printf("5.  View All Books\n");
    printf("6.  Issue Book\n");
    printf("7.  Return Book\n");
    printf("8.  List Issued Books\n");
    printf("9.  Save\n");
    printf("10. Exit\n");
    printf("----------------------------------------\n");
}

int main(void)
{
    int choice;

    load_data();
    printf("Welcome to Library Management System!\n");
    printf("Loaded %d book(s) and %d issue record(s).\n",
           book_count, issue_count);

    for (;;) {
        show_menu();
        choice = read_int("Enter your choice: ");

        switch (choice) {
            case 1: add_book(); break;
            case 2: update_book(); break;
            case 3: remove_book(); break;
            case 4: search_book(); break;
            case 5: view_all_books(); break;
            case 6: issue_book(); break;
            case 7: return_book(); break;
            case 8: list_issued_books(); break;
            case 9:
                if (save_data())
                    printf("All data saved successfully.\n");
                break;
            case 10:
                if (save_data())
                    printf("Data saved. Thank you!\n");
                else
                    printf("Warning: data could not be saved.\n");
                return EXIT_SUCCESS;
            default:
                printf("Invalid choice. Select 1 to 10.\n");
        }
        pause_screen();
    }
}
