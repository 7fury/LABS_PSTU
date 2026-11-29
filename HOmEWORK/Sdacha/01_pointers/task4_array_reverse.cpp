// Задача 4. Переворот массива с помощью указателей

#include <iostream>
#include <clocale>

using namespace std;

const int MAX_SIZE = 100;

// Два указателя идут навстречу друг другу и меняют элементы местами
void reverseArray(int* a, int n)
{
    int* left = a;
    int* right = a + n - 1;

    while (left < right)
    {
        int temp = *left;
        *left = *right;
        *right = temp;

        ++left;
        --right;
    }
}

void printArray(const int* a, int n)
{
    for (const int* p = a; p < a + n; ++p)
        cout << *p << " ";

    cout << endl;
}

int main()
{
    setlocale(LC_ALL, ".65001");

    int n;
    int a[MAX_SIZE];

    cout << "Введите размер массива: ";
    cin >> n;

    if (n <= 0 || n > MAX_SIZE)
    {
        cout << "Ошибка: размер должен быть от 1 до " << MAX_SIZE << endl;
        return 1;
    }

    cout << "Введите " << n << " чисел: ";
    for (int i = 0; i < n; ++i)
        cin >> a[i];

    cout << "Исходный массив:  ";
    printArray(a, n);

    reverseArray(a, n);

    cout << "Обратный массив:  ";
    printArray(a, n);

    return 0;
}
