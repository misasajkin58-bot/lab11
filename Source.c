#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define N 10
#define M 100
#define PI 3.141592653589793

// Задание 1 (вариант 10): округлить в большую сторону все элементы массива
void Task1() {
    float A[N], B[N], temp, sumA = 0, sumB = 0;

    printf("\nЗадание 1\n");
    for (int i = 0; i < N; i++) {
        printf("a[%d] = ", i + 1);
        scanf("%f", &temp);
        A[i] = temp;
    }

    for (int i = 0; i < N; i++) {
        B[i] = ceilf(A[i]) + 0.0f;   // + 0.0f убирает "-0"
        sumA += A[i];
        sumB += B[i];
    }

    printf("\n| индекс | исходное значение | новое значение |\n");
    for (int i = 0; i < N; i++)
        printf("| %6d | %17.3f | %14.3f |\n", i + 1, A[i], B[i]);

    printf("\nСреднее исходного массива = %.3f", sumA / N);
    printf("\nСреднее нового массива    = %.3f\n", sumB / N);
}

// Задание 2 (вариант 10): y = x^2 + 2*pi*cos(pi*x), интервал [0.1; 2.5]
double Func(double x) {
    return x * x + 2 * PI * cos(PI * x);
}

void Task2() {
    double Y[M];
    double a = 0.1, b = 2.5;
    double step = (b - a) / (M - 1);
    double sumPos = 0, sumNeg = 0;
    int cntPos = 0, cntNeg = 0;

    printf("\nЗадание 2\n");
    for (int i = 0; i < M; i++) {
        Y[i] = Func(a + i * step);

        if (Y[i] > 0) {
            sumPos += Y[i];
            cntPos++;
        }
        else if (Y[i] < 0) {
            sumNeg += Y[i];
            cntNeg++;
        }
    }

    printf("Массив Y: сумма(+) = %.4lf, сумма(-) = %.4lf, ", sumPos, sumNeg);
    printf("кол-во(+) = %d, кол-во(-) = %d, ", cntPos, cntNeg);
    if (cntPos > 0)
        printf("среднее положительных = %.4lf\n", sumPos / cntPos);
    else
        printf("положительных элементов нет\n");
}

// Задание 3 (ДЗ): (x-1)(x-3)...(x-63) / ((x-2)(x-4)...(x-64))
// Множители берутся парами (x-(2k-1)) / (x-2k), k = 1..32,
// чтобы не накапливать слишком большие числа.
int Correct(double x) {
    for (int k = 1; k <= 32; k++)
        if (x == 2.0 * k)
            return 0;
    return 1;
}

double DZ(double x) {
    double p = 1;
    for (int k = 1; k <= 32; k++)
        p *= (x - (2 * k - 1)) / (x - 2 * k);
    return p;
}

void Task3() {
    double x;

    printf("\nЗадание 3. Произведение\n");
    printf("Введите x: ");
    scanf("%lf", &x);

    if (!Correct(x)) {
        printf("Неверное значение: знаменатель равен нулю\n");
        return;
    }

    printf("Значение выражения = %.8lf\n", DZ(x));
}

int main() {
    int n;

#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    setlocale(LC_ALL, "RU");

    do {
        printf("\nПрактическая работа №11");
        printf("\n1 - Задание 1");
        printf("\n2 - Задание 2");
        printf("\n3 - Задание 3");
        printf("\n0 - выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &n) != 1)
            return 1;

        switch (n) {
        case 1: Task1(); break;
        case 2: Task2(); break;
        case 3: Task3(); break;
        case 0: printf("Выход\n"); break;
        default: printf("Нет такого пункта\n");
        }

    } while (n != 0);

    return 0;
}
