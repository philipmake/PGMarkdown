#include <stdio.h>
#include <ctype.h>

void scan_header(char** pcurr)
{
    char* curr = *pcurr;
    int cnt = 0;

    while (*curr == '#') {
        cnt++;
        curr++;
    }

    if (*curr == ' ') {
        printf("H%d: ", cnt);
        curr++; // skip the space

        while (*curr != '\0' && *curr != '\n') {
            putchar(*curr);
            curr++;
        }
        putchar('\n');

        *pcurr = curr;
    } else {
        printf("Invalid header syntax\n");
        while (*curr != '\0' && *curr != '\n') curr++;
        *pcurr = curr;
    }
}

void scan_hline(char** pcurr)
{
    char* curr = *pcurr;

    printf("Line: ");
    while (*curr == '-') {
        putchar(*curr);
        curr++;
    }
    putchar('\n');
    *pcurr = curr;
}

void scan_list(char** pcurr)
{
    char* curr = *pcurr;
    curr++; // skip '-'

    if (*curr == ' ') {
        curr++; // skip space
        printf("List: ");
        while (*curr != '\0' && *curr != '\n') {
            putchar(*curr);
            curr++;
        }
        putchar('\n');
    } else {
        printf("Invalid list syntax\n");
        while (*curr != '\0' && *curr != '\n') curr++;
    }

    *pcurr = curr;
}

int tokenizer(char* buff)
{
    printf("Starting tokenizer....\n");

    char* curr = buff;

    while (*curr != '\0') {
        char ch = *curr;

        if (isspace(ch)) {
            curr++;
            continue;
        }

        if (ch == '#') {
            if (curr == buff || *(curr - 1) == '\n') {
                scan_header(&curr);
                continue;
            }
        }

        if (ch == '-' && *(curr + 1) == '-') {
            scan_hline(&curr);
            continue;
        }

        if (ch == '-' && *(curr + 1) == ' ') {
            scan_list(&curr);
            continue;
        }

        // If no known token matches, just skip the line
        while (*curr != '\0' && *curr != '\n') {
            putchar(*curr);
            curr++;
        }
        putchar('\n');

        // Move past newline
        if (*curr == '\n') {
            curr++;
        }
    }

    return 0;
}
