#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>

#define N 100

double f(double x);
double* full_elements(double* ptr_array, int n);
int put_elements(double* ptr_array, int n);
double* calc_elements(double* ptr_array, int n);
double sum_elements(double* ptr_array, int begin, int end);
int find_element(double* ptr_array, int n, double element);
int max_element(double* ptr_array, int n, int ka);
int max_less(double* ptr_array, int n, double a);

int main(void)
{
    setlocale(LC_ALL, "ru_RU.UTF-8");

    double array[N], element, a;
    int size, begin, end, ka, k;

    printf("\nЗадание 1\n");
    printf("Введите размер массива (1-100): ");
    if (scanf("%d", &size) != 1 || size < 1 || size > N)
    {
        printf("Неверный размер массива\n");
        return 1;
    }

    full_elements(array, size);
    printf("Исходный массив:\n");
    put_elements(array, size);

    calc_elements(array, size);
    printf("Преобразованный массив:\n");
    put_elements(array, size);

    printf("\nЗадание 2\n");
    printf("Введите начальный и конечный индексы: ");
    if (scanf("%d%d", &begin, &end) != 2)
        return 1;

    if (begin >= 0 && end < size && begin <= end)
        printf("Сумма элементов = %.2f\n", sum_elements(array, begin, end));
    else
        printf("Неверные индексы\n");

    printf("Введите значение для поиска: ");
    if (scanf("%lf", &element) != 1)
        return 1;

    k = find_element(array, size, element);
    if (k == -1)
        printf("Элемент не найден\n");
    else
        printf("Индекс найденного элемента = %d\n", k);

    printf("\nЗадание 3 (вариант 8)\n");
    printf("Введите индекс ka: ");
    if (scanf("%d", &ka) != 1)
        return 1;

    if (ka >= 0 && ka < size)
        printf("Порядковый номер максимального элемента = %d\n",
            max_element(array, size, ka));
    else
        printf("Неверный индекс\n");

    printf("\nДЗ (вариант 8)\n");
    printf("Введите значение A: ");
    if (scanf("%lf", &a) != 1)
        return 1;

    k = max_less(array, size, a);
    if (k == -1)
        printf("Подходящих элементов нет\n");
    else
        printf("Порядковый номер элемента = %d\n", k);

    return 0;
}

double f(double x)
{
    return fabs(exp(x) - 2) - x * x;
}

double* full_elements(double* ptr_array, int n)
{
    double h = 0;
    if (n > 1)
        h = 2.0 / (n - 1);

    for (int i = 0; i < n; i++)
        ptr_array[i] = f(1 + i * h);

    return ptr_array;
}

int put_elements(double* ptr_array, int n)
{
    for (int i = 0; i < n; i++)
        printf("array[%d] = %.4f\n", i, ptr_array[i]);

    return n;
}

double* calc_elements(double* ptr_array, int n)
{
    for (int i = 0; i < n; i++)
        ptr_array[i] = (int)ptr_array[i];

    return ptr_array;
}

double sum_elements(double* ptr_array, int begin, int end)
{
    double sum = 0;
    for (int i = begin; i <= end; i++)
        sum += ptr_array[i];

    return sum;
}

int find_element(double* ptr_array, int n, double element)
{
    for (int i = 0; i < n; i++)
        if (ptr_array[i] == element)
            return i;

    return -1;
}

int max_element(double* ptr_array, int n, int ka)
{
    int k = ka;
    for (int i = ka + 1; i < n; i++)
        if (ptr_array[i] > ptr_array[k])
            k = i;

    return k + 1;
}

int max_less(double* ptr_array, int n, double a)
{
    int k = -1;
    for (int i = 0; i < n; i++)
    {
        if (ptr_array[i] < a)
        {
            if (k == -1 || ptr_array[i] > ptr_array[k])
                k = i;
        }
    }

    if (k == -1)
        return -1;

    return k + 1;
}