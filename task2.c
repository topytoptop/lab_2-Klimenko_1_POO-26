#include <stdio.h>
#include <math.h>

typedef struct 
{
    double x, y, z;
    char name[50];
} Vector;

void print_vector(Vector v) 
{
    printf("Vector %s: (%.2f, %.2f, %.2f)\n", v.name, v.x, v.y, v.z);
}

double dot_product(Vector a, Vector b) 
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vector cross_product(Vector a, Vector b) 
{
    Vector c;
    c.x = a.y * b.z - a.z * b.y;
    c.y = a.z * b.x - a.x * b.z;
    c.z = a.x * b.y - a.y * b.x;
    return c;
}

double vector_length(Vector v) 
{
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

int main(void) 
{
    Vector a = {1, 2, 3, "A"};
    Vector b = {4, 5, 6, "B"};
    Vector c;

    print_vector(a);
    print_vector(b);

    printf("\nSkalyarnoe proizvedenie: %.2f\n", dot_product(a, b));

    c = cross_product(a, b);
    printf("Vektornoe proizvedenie:\n");
    print_vector(c);

    printf("\nModul vektora A: %.2f\n", vector_length(a));
    printf("Modul vektora B: %.2f\n", vector_length(b));

    return 0;
}