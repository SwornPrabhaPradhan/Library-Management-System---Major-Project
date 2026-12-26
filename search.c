#include "search.h"
#include "common.h"
#include "book.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>

static int contains_ignore_case(const char *text, const char *key)
{
    size_t n = strlen(key);
    const char *p;

    if (n == 0)
        return 1;

    for (p = text; *p != '\0'; p++) {
        size_t i;
        for (i = 0; i < n && p[i] != '\0'; i++) {
            if (tolower((unsigned char)p[i]) !=
                tolower((unsigned char)key[i]))
                break;
        }
        if (i == n)
            return 1;
    }
    return 0;
}

static void show_book(const Book *b)
{
    printf("%-8d %-30.30s %-24.24s %-8d\n",
           b->id, b->title, b->author, b->quantity);
}

void search_book(void)
{
    int choice, found = 0, i;
    char key[TITLE_LEN];

    printf("\nSEARCH BOOK\n");
    printf("1. By Book ID\n2. By Book Name\n3. By Author Name\n4. Back\n");
    choice = read_int("Choose an option: ");

    if (choice == 1) {
        int index = find_book_index_by_id(read_int("Enter Book ID: "));
        if (index >= 0) {
            printf("%-8s %-30s %-24s %-8s\n",
                   "ID", "Title", "Author", "Available");
            show_book(&books[index]);
            found = 1;
        }
    } else if (choice == 2 || choice == 3) {
        read_text(choice == 2 ? "Enter book name: " : "Enter author name: ",
                  key, sizeof(key));
        printf("%-8s %-30s %-24s %-8s\n",
               "ID", "Title", "Author", "Available");
        for (i = 0; i < book_count; i++) {
            const char *field = (choice == 2) ? books[i].title : books[i].author;
            if (contains_ignore_case(field, key)) {
                show_book(&books[i]);
                found = 1;
            }
        }
    } else if (choice == 4) {
        return;
    } else {
        printf("Invalid option.\n");
        return;
    }

    if (!found)
        printf("No matching book found.\n");
}
