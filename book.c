#include "book.h"
#include "common.h"
#include "file.h"
#include <stdio.h>
#include <string.h>

int find_book_index_by_id(int id)
{
    int i;
    for (i = 0; i < book_count; i++) {
        if (books[i].id == id)
            return i;
    }
    return -1;
}

void add_book(void)
{
    Book item;

    if (book_count >= MAX_BOOKS) {
        printf("Book storage is full.\n");
        return;
    }

    item.id = read_int("Enter Book ID: ");
    if (item.id <= 0 || find_book_index_by_id(item.id) != -1) {
        printf("Book ID must be positive and unique.\n");
        return;
    }

    read_text("Enter Book Title: ", item.title, TITLE_LEN);
    read_text("Enter Author Name: ", item.author, AUTHOR_LEN);
    item.quantity = read_int("Enter available quantity: ");

    if (item.quantity < 0) {
        printf("Quantity cannot be negative.\n");
        return;
    }

    books[book_count++] = item;
    if (save_data())
        printf("Book added successfully.\n");
}

void update_book(void)
{
    int id = read_int("Enter Book ID to update: ");
    int index = find_book_index_by_id(id);
    char input[TITLE_LEN];

    if (index == -1) {
        printf("Book not found.\n");
        return;
    }

    printf("Current title: %s\n", books[index].title);
    printf("Current author: %s\n", books[index].author);
    printf("Current available quantity: %d\n", books[index].quantity);

    printf("Enter new title (press Enter to keep current): ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = '\0';
        if (input[0] != '\0')
            snprintf(books[index].title, TITLE_LEN, "%s", input);
    }

    printf("Enter new author (press Enter to keep current): ");
    if (fgets(input, sizeof(input), stdin) != NULL) {
        input[strcspn(input, "\n")] = '\0';
        if (input[0] != '\0')
            snprintf(books[index].author, AUTHOR_LEN, "%s", input);
    }

    int quantity = read_int("Enter new available quantity: ");
    if (quantity < 0) {
        printf("Quantity cannot be negative. Update cancelled.\n");
        return;
    }
    books[index].quantity = quantity;

    if (save_data())
        printf("Book updated successfully.\n");
}

void remove_book(void)
{
    int id = read_int("Enter Book ID to remove: ");
    int index = find_book_index_by_id(id);
    int i;

    if (index == -1) {
        printf("Book not found.\n");
        return;
    }

    for (i = 0; i < issue_count; i++) {
        if (issues[i].book_id == id && !issues[i].returned) {
            printf("Cannot remove: this book is currently issued.\n");
            return;
        }
    }

    if (read_int("Confirm removal? (1 = Yes, 0 = No): ") != 1) {
        printf("Removal cancelled.\n");
        return;
    }

    for (i = index; i < book_count - 1; i++)
        books[i] = books[i + 1];
    book_count--;

    if (save_data())
        printf("Book removed successfully.\n");
}
