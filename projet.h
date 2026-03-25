#ifndef PROJET_H
#define PROJET_H

#define NMAX 100

typedef struct {
    char type; // 'k'=constante, 'v'=variable x, 'o'=opérateur, 'f'=fonction
    float val;
    char op;
    char f;
} Token;

typedef struct {
    Token t[NMAX];
    int top;
} Pile;

Pile traduction(char * expression);
float evalpile(Pile *p, float x_val);

#endif