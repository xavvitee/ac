#include <stdio.h>
#include "calc.h"

int main(void)
{
    double a, b;
    char op;
    int err = 0;

    printf("Введіть вираз (напр. 3 + 4): ");
    if (scanf("%lf %c %lf", &a, &op, &b) != 3) {
        fprintf(stderr, "Wrong input\n");
        return 1;
    }

    switch (op) {
    case '+': printf("= %g\n", calc_add(a, b)); break;
    case '-': printf("= %g\n", calc_sub(a, b)); break;
    case '*': printf("= %g\n", calc_mul(a, b)); break;
    case '/': {
        double r = calc_div(a, b, &err);
        if (err) { fprintf(stderr, "Division by zero\n"); return 1; }
        printf("= %g\n", r);
        break;
    }
    default:
        fprintf(stderr, "Unknown operation\n");
        return 1;
    }
    return 0;
}
