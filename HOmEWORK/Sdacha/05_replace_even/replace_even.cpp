// Задача 5. Замена четных элементов на сумму соседей.
// Четный элемент заменяется на сумму левого и правого соседей.
// Если четный элемент первый или последний, он заменяется на 0.

#include <iostream>
#include <clocale>

using namespace std;

// Копируем исходный массив, чтобы соседи брались из него,
// а не из уже измененного массива
void replaceEven(int* a, int n)
{
    int* original = new int[n];

    for (int i = 0; i < n; ++i)
        original[i] = a[i];

    for (int i = 0; i < n; ++i)
    {
        if (original[i] % 2 == 0)
        {
            if (i == 0 || i == n - 1)
                a[i] = 0;
            else
                a[i] = original[i - 1] + original[i + 1];
        }
    }

    delete[] original;
}

void printArray(const int* a, int n)
{
    for (int i = 0; i < n; ++i)
        cout << a[i] << " ";
}

int main()
{
    setlocale(LC_ALL, ".65001");

    int n;

    cout << "Введите размер массива: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Ошибка: размер должен быть больше нуля." << endl;
        return 1;
    }

    int* a = new int[n];

    cout << "Введите " << n << " чисел: ";
    for (int i = 0; i < n; ++i)
        cin >> a[i];

    cout << "Исходный массив: ";
    printArray(a, n);
    cout << endl;

    replaceEven(a, n);

    cout << "Новый массив:    ";
    printArray(a, n);
    cout << endl;

    delete[] a;

    return 0;
}
