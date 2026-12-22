#include <iostream>
#include <iomanip>
#include <cmath>
#include <clocale>
#include <limits>

using namespace std;

// Задача 5 (вариант 22, задача 1):
// Дана последовательность из n целых чисел. Найти сумму элементов
// с нечетными номерами (нумерация с 1).
void task5()
{
    int n;
    cout << "\n--- Задача 5: сумма элементов с нечётными номерами ---\n";
    cout << "Введите количество элементов n: ";
    cin >> n;

    long long sum = 0;
    int x;
    cout << "Введите " << n << " целых чисел: ";
    for (int i = 1; i <= n; ++i)   // цикл с параметром
    {
        cin >> x;
        if (i % 2 != 0)
            sum += x;
    }
    cout << "Сумма элементов с нечётными номерами = " << sum << "\n";
}

// Задача 27 (вариант 22, задача 2):
// Дана последовательность целых чисел, за которой следует 0.
// Найти сумму минимального и максимального элементов.
void task27()
{
    cout << "\n--- Задача 27: сумма минимального и максимального элементов ---\n";
    cout << "Введите последовательность целых чисел (конец последовательности — 0): ";

    int x;
    cin >> x;
    if (x == 0)
    {
        cout << "Последовательность пуста, результат не определён.\n";
        return;
    }

    int minValue = x;
    int maxValue = x;
    int count = 1;

    // Цикл с условием (do-while): признак окончания — число 0.
    do
    {
        cin >> x;
        if (x == 0)
            break;
        if (x < minValue) minValue = x;
        if (x > maxValue) maxValue = x;
        ++count;
    } while (true);

    cout << "Минимум = " << minValue << ", максимум = " << maxValue << "\n";
    cout << "Сумма минимального и максимального элементов = "
         << minValue + maxValue << "\n";
}

// Задача 56 (вариант 22, задача 3):
// Вычислить P = (1 + sin 0,1)(1 + sin 0,2)...(1 + sin 10).
// Шаг аргумента 0,1 рад, всего 100 сомножителей.
void task56()
{
    cout << "\n--- Задача 56: произведение (1 + sin(0.1))...(1 + sin(10)) ---\n";
    double product = 1.0;
    int k = 1;
    while (k <= 100)               // цикл с предусловием
    {
        double argument = k / 10.0;
        product *= (1.0 + sin(argument));
        ++k;
    }
    cout << scientific << setprecision(10);
    cout << "P = " << product << "\n";
    cout << fixed << setprecision(10);
}

int main()
{
    setlocale(LC_ALL, ".65001");

    cout << "===== Лабораторная работа №2, вариант 22 =====\n";

    task5();
    task27();
    task56();

    return 0;
}
