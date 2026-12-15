# Лабораторная работа №2
**Дисциплина:** Программирование
**Тема:** Структуры

## Задача 1 — структура с указателем на функцию

### Постановка задачи
Создать структуру, одно из полей которой является указателем на функцию. Вызвать эту функцию через имя переменной структуры и поле указателя на функцию.

### Математическая модель
Указатель на функцию `int (*operation)(int, int)` хранит адрес функции, принимающей два целых числа и возвращающей целое значение. Присваивая полю разные функции, мы меняем поведение структуры без изменения кода.

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| x, y | int | Операнды |
| operation | int (*)(int, int) | Указатель на функцию |
| calc | Calculator | Переменная структуры |
| result | int | Результат вычисления |

### Код программы
```c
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
```

### Результаты выполненной работы
![Вывод программы task1](screenshots/task1.png)
...

## Задача 2 — структура для вектора в трёхмерном пространстве

### Постановка задачи
Реализовать структуру для вектора в 3D пространстве и добавить функции: скалярное умножение, векторное произведение, модуль вектора, распечатка вектора. В структуре должно быть поле для хранения имени вектора.

### Математическая модель
- Скалярное произведение: $a \cdot b = a_x b_x + a_y b_y + a_z b_z$
- Векторное произведение: $c_x = a_y b_z - a_z b_y$, $c_y = a_z b_x - a_x b_z$, $c_z = a_x b_y - a_y b_x$
- Модуль вектора: $|a| = \sqrt{a_x^2 + a_y^2 + a_z^2}$

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| x, y, z | double | Координаты вектора |
| name | char[50] | Имя вектора |
| a, b, c | Vector | Векторы |

### Код программы
```c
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
```

### Результаты выполненной работы
![Вывод программы task2](screenshots/task2.png)

---

## Задача 3 — вычисление комплексной экспоненты

### Постановка задачи
Используя структуру для представления комплексного числа, вычислить комплексную экспоненту $e^z$ для числа $z \in \mathbb{C}$ по формуле Тейлора:
$$e^z = 1 + z + \frac{z^2}{2!} + \frac{z^3}{3!} + \cdots + \frac{z^n}{n!}$$
Создать свою структуру и функции для работы с комплексными числами (не использовать `complex.h`).

### Математическая модель
Комплексное число $z = a + bi$. Операции:
- Сложение: $(a_1+a_2) + (b_1+b_2)i$
- Умножение: $(a_1 a_2 - b_1 b_2) + (a_1 b_2 + a_2 b_1)i$
- Умножение на скаляр: $\lambda z = \lambda a + \lambda b i$

Рекуррентная формула для ряда: $T_i = T_{i-1} \cdot \frac{z}{i}$

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| re, im | double | Действительная и мнимая части |
| z | Complex | Аргумент экспоненты |
| sum | Complex | Сумма ряда |
| term | Complex | Текущий член ряда |
| n | int | Количество членов ряда |

### Код программы
```c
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
```

### Результаты выполненной работы
![Вывод программы task3](screenshots/task3.png)

---

## Задача 4 — структура с битовыми полями для даты

### Постановка задачи
Используя битовые поля в структуре C, создать структуру для хранения даты.

### Математическая модель
Битовые поля позволяют задать точное количество бит для каждого поля:
- `day : 5` — 5 бит = 32 значения (0-31), хватает для дней.
- `month : 4` — 4 бита = 16 значений (0-15), хватает для месяцев.
- `year : 8` — 8 бит = 256 значений (0-255), храним год относительно 2000.

Обычная структура заняла бы 12 байт (3 × 4), с битовыми полями — 4 байта.

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| day | unsigned int : 5 | День месяца |
| month | unsigned int : 4 | Месяц |
| year | unsigned int : 8 | Год (относительно 2000) |
| birth, today | Date | Даты |

### Код программы
```c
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
```

### Результаты выполненной работы
![Вывод программы task4](screenshots/task4.png)

---

## Задача 5 — реализация двусвязного списка

### Постановка задачи
Реализовать структуру и функции для создания и наполнения двусвязного списка, а также функции для его обхода и распечатки:
- Прямой обход списка с выводом значений;
- Обратный обход списка с выводом значений.

Код написать в общем виде, используя указатели `void*` на произвольные данные, хранимые в узлах списка.

### Математическая модель
Двусвязный список — это последовательность узлов, каждый из которых содержит:
- `data` — указатель `void*` на произвольные данные;
- `prev` — указатель на предыдущий узел;
- `next` — указатель на следующий узел.

Структура `List` хранит указатели на первый (`head`) и последний (`tail`) узлы. Прямой обход идёт от `head` через `next`, обратный — от `tail` через `prev`.

### Список идентификаторов
| Имя переменной | Тип данных | Описание |
|---|---|---|
| data | void * | Указатель на произвольные данные |
| prev, next | Node * | Указатели на соседние узлы |
| head, tail | Node * | Границы списка |
| list | List | Переменная списка |
| current | Node * | Текущий узел при обходе |

### Код программы
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node 
{
    void *data;
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct 
{
    Node *head;
    Node *tail;
} List;

void push_back(List *list, void *value) 
{
    Node *n = malloc(sizeof(Node));
    n->data = value;
    n->next = NULL;
    n->prev = list->tail;

    if (list->tail) list->tail->next = n;
    else list->head = n;

    list->tail = n;
}

void print_list_forward(List *list) 
{
    printf("Pryamoy obhod: ");
    for (Node *current = list->head; current; current = current->next) 
    {
        printf("%s ", (char *)current->data);
    }
    printf("\n");
}

void print_list_backward(List *list) 
{
    printf("Obratnyy obhod: ");
    for (Node *current = list->tail; current; current = current->prev) 
    {
        printf("%s ", (char *)current->data);
    }
    printf("\n");
}

int main(void) 
{
    List list = {NULL, NULL};

    char *s1 = "Hello";
    char *s2 = "World";
    char *s3 = "from";
    char *s4 = "C";

    push_back(&list, s1);
    push_back(&list, s2);
    push_back(&list, s3);
    push_back(&list, s4);

    print_list_forward(&list);
    print_list_backward(&list);

    return 0;
}
```

### Результаты выполненной работы
![Вывод программы task5](screenshots/task5.png)

## Информация о студенте
**Клименко Александра**, 1 курс, группа **ПОО-26**
