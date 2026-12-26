#include "file.h"
#include "common.h"
#include <stdio.h>

void load_data(void)
{
    FILE *fp = fopen(BOOK_FILE, "rb");

    if (fp != NULL) {
        book_count = (int)fread(books, sizeof(Book), MAX_BOOKS, fp);
        fclose(fp);
    }

    fp = fopen(ISSUE_FILE, "rb");
    if (fp != NULL) {
        issue_count = (int)fread(issues, sizeof(Issue), MAX_ISSUES, fp);
        fclose(fp);
    }

    for (int i = 0; i < issue_count; i++) {
        if (issues[i].issue_id >= next_issue_id)
            next_issue_id = issues[i].issue_id + 1;
    }
}

int save_data(void)
{
    FILE *fp = fopen(BOOK_FILE, "wb");

    if (fp == NULL) {
        perror("Unable to open books file");
        return 0;
    }
    if (fwrite(books, sizeof(Book), (size_t)book_count, fp) !=
        (size_t)book_count) {
        perror("Unable to write books file");
        fclose(fp);
        return 0;
    }
    fclose(fp);

    fp = fopen(ISSUE_FILE, "wb");
    if (fp == NULL) {
        perror("Unable to open issues file");
        return 0;
    }
    if (fwrite(issues, sizeof(Issue), (size_t)issue_count, fp) !=
        (size_t)issue_count) {
        perror("Unable to write issues file");
        fclose(fp);
        return 0;
    }
    fclose(fp);
    return 1;
}
