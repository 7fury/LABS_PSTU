// Задача 4. Изменение размера динамического массива:
// увеличение (прибавить элементы) и уменьшение (убрать элементы)

#include <iostream>
#include <clocale>

using namespace std;

// Создаём новый массив нужного размера, переносим старые элементы,
// старую память освобождаем и возвращаем указатель на новый массив
int* resizeArray(int* a, int oldSize, int newSize)
{
    int* result = new int[newSize];

    int copyCount = (oldSize < newSize) ? oldSize : newSize;

    for (int i = 0; i < copyCount; ++i)
        result[i] = a[i];

    delete[] a;

    return result;
}

void printArray(const int* a, int n)
{
    if (n == 0)
    {
        cout << "(массив пуст)";
        return;
    }

    for (int i = 0; i < n; ++i)
        cout << a[i] << " ";
}

int main()
{
    setlocale(LC_ALL, ".65001");

    int n;

    cout << "Введите начальный размер массива: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Ошибка: размер должен быть больше нуля." << endl;
        return 1;
    }

    int* a = new int[n];

    cout << "Введите элементы (" << n << " шт.): ";
    for (int i = 0; i < n; ++i)
        cin >> a[i];

    cout << "\nИсходный массив (" << n << " шт.): ";
    printArray(a, n);
    cout << endl;

    // ---------- Увеличение размера ----------
    int addCount;

    cout << "\nСколько элементов добавить: ";
    cin >> addCount;

    if (addCount < 0)
    {
        cout << "Ошибка: количество не может быть отрицательным." << endl;
        delete[] a;
        return 1;
    }

    int oldSize = n;
    n = n + addCount;
    a = resizeArray(a, oldSize, n);

    if (addCount > 0)
    {
        cout << "Введите новые элементы (" << addCount << " шт.): ";
        for (int i = oldSize; i < n; ++i)
            cin >> a[i];
    }

    cout << "После увеличения (" << n << " шт.): ";
    printArray(a, n);
    cout << endl;

    // ---------- Уменьшение размера ----------
    int removeCount;

    cout << "\nСколько элементов убрать с конца: ";
    cin >> removeCount;

    if (removeCount < 0 || removeCount > n)
    {
        cout << "Ошибка: можно убрать от 0 до " << n << " элементов." << endl;
        delete[] a;
        return 1;
    }

    oldSize = n;
    n = n - removeCount;
    a = resizeArray(a, oldSize, n);

    cout << "После уменьшения (" << n << " шт.): ";
    printArray(a, n);
    cout << endl;

    delete[] a;

    return 0;
}
