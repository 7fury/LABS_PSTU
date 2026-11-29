// Задача 3. Поиск максимального элемента массива с помощью указателей

#include <iostream>
#include <clocale>

using namespace std;

const int MAX_SIZE = 100;

// Возвращаем указатель на максимальный элемент
int* findMax(int* a, int n)
{
    int* maxPtr = a;

    for (int* p = a + 1; p < a + n; ++p)
    {
        if (*p > *maxPtr)
            maxPtr = p;
    }

    return maxPtr;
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

    int* maxPtr = findMax(a, n);

    // Разность указателей даёт индекс элемента
    cout << "Максимальный элемент = " << *maxPtr << endl;
    cout << "Его индекс = " << (maxPtr - a)
         << " (номер " << (maxPtr - a) + 1 << ")" << endl;

    return 0;
}
