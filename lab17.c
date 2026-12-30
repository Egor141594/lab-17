#define _CRT_SECURE_NO_WARNINGS
#define NOMINMAX
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
int *full_array(int *a, int n)
{
    for (int i = 0; i < n; i++)
        a[i] = rand() % 10000;
    return a;
}
int put_array(int *a, int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    puts("");
    return n;
}
void swap(int *a, int *b)
{
    int t = *a;
    *a = *b;
    *b = t;
}
void sort_bubble(int *a, int n)
{
    for (int end = n - 1; end > 0; end--)
    {
        int changed = 0;
        for (int j = 0; j < end; j++)
            if (a[j] > a[j + 1])
            {
                swap(a + j, a + j + 1);
                changed = 1;
            }
        if (!changed) break;
    }
}
void sort_kokteil(int *a, int n)
{
    int l = 0, r = n - 1;
    while (l < r)
    {
        for (int i = l; i < r; i++)
            if (a[i] > a[i + 1]) swap(a + i, a + i + 1);
        r--;
        for (int i = r; i > l; i--)
            if (a[i] < a[i - 1]) swap(a + i, a + i - 1);
        l++;
    }
}
void sort_select(int *a, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int k = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[k]) k = j;
        swap(a + i, a + k);
    }
}
void sort_insert(int *a, int n)
{
    for (int i = 1; i < n; i++)
    {
        int x = a[i], j = i;
        while (j > 0 && a[j - 1] > x)
        {
            a[j] = a[j - 1];
            j--;
        }
        a[j] = x;
    }
}
long long comb(int *a, int n, double factor)
{
    int gap = n, changed = 1;
    long long count = 0;
    while (gap > 1 || changed)
    {
        gap = (int)(gap / factor);
        if (gap < 1) gap = 1;
        changed = 0;
        for (int i = gap; i < n; i++)
        {
            count++;
            if (a[i - gap] > a[i])
            {
                swap(a + i - gap, a + i);
                changed = 1;
            }
        }
    }
    return count;
}
int ordered(int *a, int n)
{
    for (int i = 1; i < n; i++)
        if (a[i] < a[i - 1]) return 0;
    return 1;
}
void experiment(int *a, int *b, int n)
{
    double factors[] = {1.1, 1.2, 1.3, 1.4, 1.5, 2.0};
    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);
    puts("Коэффициент   Первый шаг   Сравнения   Среднее время (мс)");
    for (int i = 0; i < 6; i++)
    {
        double total = 0;
        long long count = 0;
        for (int j = 0; j < 5; j++)
        {
            memcpy(b, a, n * sizeof(int));
            QueryPerformanceCounter(&start);
            count = comb(b, n, factors[i]);
            QueryPerformanceCounter(&end);
            if (!ordered(b, n))
            {
                puts("Ошибка сортировки");
                return;
            }
            total += 1000.0 * (double)(end.QuadPart - start.QuadPart) / (double)freq.QuadPart;
        }
        printf("%6.1f %13d %13lld %14.5f\n", factors[i], (int)(n / factors[i]), count, total / 5);
    }
}
int main(void)
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    srand((unsigned)time(NULL));
    int n, k;
    printf("Размер массива: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 50000) return 1;
    int *a = malloc(n * sizeof(int)), *b = malloc(n * sizeof(int));
    if (!a || !b)
    {
        free(a);
        free(b);
        return 1;
    }
    full_array(a, n);
    while (1)
    {
        puts("1. Пузырьковая  2. Шейкерная  3. Выбором  4. Вставками");
        puts("5. Эксперимент с расчёской  6. Печать  0. Выход");
        if (scanf("%d", &k) != 1 || !k) break;
        if (k == 5)
        {
            experiment(a, b, n);
            continue;
        }
        if (k == 6)
        {
            put_array(a, n);
            continue;
        }
        if (k < 1 || k > 4) continue;
        memcpy(b, a, n * sizeof(int));
        clock_t t = clock();
        switch (k)
        {
        case 1:
            sort_bubble(b, n);
            break;
        case 2:
            sort_kokteil(b, n);
            break;
        case 3:
            sort_select(b, n);
            break;
        case 4:
            sort_insert(b, n);
            break;
        }
        double seconds = (double)(clock() - t) / CLOCKS_PER_SEC;
        put_array(a, n);
        put_array(b, n);
        printf("Время %.6f с\n", seconds);
    }
    free(a);
    free(b);
    return 0;
}
