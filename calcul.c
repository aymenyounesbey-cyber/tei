#include "projet.h"
#include <stdio.h>
#include <math.h>

float op_binaire(float a, float b, char op) {
    switch(op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return (b != 0) ? a / b : 0;
        case '^': return powf(a, b);
        default: return 0;
    }
}

float op_unaire(float a, char f) {
    switch(f) {
        case 'c': return cosf(a);
        case 's': return sinf(a);
        case 't': return tanf(a);
        case 'e': return expf(a);
        case 'r': return sqrtf(a);
        case 'l': return log10f(a);
        case 'n': return logf(a);
        default: return 0;
    }
}

float evalpile(Pile *p, float x_val) {
    float stack[NMAX];
    int idx = 0;
    for (int i = 0; i < p->top; i++) {
        Token t = p->t[i];
        if (t.type == 'k') stack[idx++] = t.val;
        else if (t.type == 'v') stack[idx++] = x_val;
        else if (t.type == 'o') {
            float b = stack[--idx];
            float a = stack[--idx];
            stack[idx++] = op_binaire(a, b, t.op);
        } else if (t.type == 'f') {
            float a = stack[--idx];
            stack[idx++] = op_unaire(a, t.f);
        }
    }
    return (idx == 1) ? stack[0] : 0;
}