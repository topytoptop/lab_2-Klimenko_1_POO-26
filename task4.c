#include <stdio.h>

typedef struct 
{
    unsigned int day : 5;
    unsigned int month : 4;
    unsigned int year : 8;
} Date;

void setDate(Date *d, int day, int month, int year) 
{
    if (day >= 1 && day <= 31) 
        d->day = day;
    else 
    {
        printf("Oshibka: den dolzhen byt ot 1 do 31\n");
        return;
    }

    if (month >= 1 && month <= 12) 
        d->month = month;
    else 
    {
        printf("Oshibka: mesyac dolzhen byt ot 1 do 12\n");
        return;
    }

    if (year >= 0 && year <= 255) 
        d->year = year;
    else 
    {
        printf("Oshibka: god dolzhen byt ot 0 do 255\n");
        return;
    }
}

void printDate(Date d) 
{
    printf("Data: %02u.%02u.%04u\n", d.day, d.month, d.year + 2000);
}

int main(void) 
{
    Date birth;

    setDate(&birth, 29, 8, 4);
    printf("Den rozhdeniya: ");
    printDate(birth);

    Date today;
    setDate(&today, 7, 12, 26);
    printf("Segodnya: ");
    printDate(today);

    printf("\nRazmer struktury Date: %lu bayt\n", sizeof(Date));

    return 0;
}