// Сумма первых n чисел Фибоначчи, вычисленных рекурсивно.
#include <iostream>
#include <clocale>

using namespace std;

int fibonacci(int n)
{
    if (n == 0) return 0;
    if (n == 1) return 1;

    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main()
{
    setlocale(LC_ALL, ".65001");

    int n;
    cout << "Введите количество чисел Фибоначчи: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Ошибка: количество должно быть больше нуля." << endl;
        return 1;
    }

    long long sum = 0;

    cout << "Числа Фибоначчи: ";
    for (int i = 0; i < n; ++i)
    {
        int value = fibonacci(i);
        sum += value;
        cout << value << (i + 1 < n ? " " : "");
    }

    cout << "\nСумма первых " << n << " чисел: " << sum << endl;
    return 0;
}
