#include "projet.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

Pile traduction(char * expression) {
    Pile p;
    p.top = 0;
    char *cursor = expression;
    char *end_ptr = NULL;

    while (*cursor != '\0') {
        if (isspace(*cursor)) { cursor++; continue; }

        float val = strtof(cursor, &end_ptr);
        if (end_ptr != cursor) {
            p.t[p.top].type = 'k';
            p.t[p.top].val = val;
            p.top++;
            cursor = end_ptr;
        } else if (*cursor == 'x') {
            p.t[p.top].type = 'v';
            p.top++;
            cursor++;
        } else if (strchr("+-*/^", *cursor)) {
            p.t[p.top].type = 'o';
            p.t[p.top].op = *cursor;
            p.top++;
            cursor++;
        } else if (isalpha(*cursor)) {
            char mot[10] = {0};
            int i = 0;
            while (isalpha(*cursor) && i < 9) mot[i++] = *cursor++;
            
            p.t[p.top].type = 'f';
            if (strcmp(mot, "cos") == 0) p.t[p.top].f = 'c';
            else if (strcmp(mot, "sin") == 0) p.t[p.top].f = 's';
            else if (strcmp(mot, "tan") == 0) p.t[p.top].f = 't';
            else if (strcmp(mot, "exp") == 0) p.t[p.top].f = 'e';
            else if (strcmp(mot, "log") == 0) p.t[p.top].f = 'l';
            else if (strcmp(mot, "ln") == 0) p.t[p.top].f = 'n';
            else if (strcmp(mot, "sqrt") == 0) p.t[p.top].f = 'r';
            else p.top--;
            p.top++;
        } else { cursor++; }
    }
    return p;
}