#include <stdio.h>

typedef struct 
{
    double re;
    double im;
} Complex;

Complex add(Complex a, Complex b) 
{
    Complex res;
    res.re = a.re + b.re;
    res.im = a.im + b.im;
    return res;
}

Complex mul(Complex a, Complex b) 
{
    Complex res;
    res.re = a.re * b.re - a.im * b.im;
    res.im = a.re * b.im + a.im * b.re;
    return res;
}

Complex div_scalar(Complex a, double s) 
{
    Complex res;
    res.re = a.re / s;
    res.im = a.im / s;
    return res;
}

int main(void) 
{
    Complex z;
    int n;

    printf("Vvedite deystvitelnuyu chast (a): ");
    scanf("%lf", &z.re);
    printf("Vvedite mnimuyu chast (b): ");
    scanf("%lf", &z.im);
    printf("Vvedite kolichestvo chlenov ryada (n): ");
    scanf("%d", &n);

    Complex sum = {1.0, 0.0};
    Complex term = {1.0, 0.0};
    for (int i = 1; i <= n; i++) 
    {
        term = mul(term, z);
        term = div_scalar(term, i);
        sum = add(sum, term);
    }

    printf("exp(z) = %.4f + %.4fi\n", sum.re, sum.im);

    return 0;
}