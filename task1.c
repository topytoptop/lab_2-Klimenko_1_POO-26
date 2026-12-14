#include <stdio.h>

int add(int a, int b) 
{
    return a + b;
}
int multiply(int a, int b) 
{
    return a * b;
}

typedef struct 
{
    int x;
    int y;
    int (*operation)(int, int);
} Calculator;

int main(void) 
{
    Calculator calc;
    calc.x = 5;
    calc.y = 3;
    calc.operation = add;
    int result = calc.operation(calc.x, calc.y);
    printf("Operation: add, Result: %d\n", result);

    calc.operation = multiply;
    result = calc.operation(calc.x, calc.y);
    printf("Operation: multiply, Result: %d\n", result);

    return 0;
}