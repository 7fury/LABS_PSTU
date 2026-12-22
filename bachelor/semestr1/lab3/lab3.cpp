#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <clocale>
#include <limits>

using namespace std;

const int MAX_SIZE = 100; // максимальный размер псевдодинамического массива

// Печать массива через указатель
void printArray(const int* a, int n)
{
    if (n <= 0)
    {
        cout << "(массив пуст)";
        return;
    }
    for (int i = 0; i < n; ++i)
        cout << *(a + i) << ' ';
}

// Формирование массива случайными числами из [-50; 49]
void fillRandom(int* a, int n)
{
    for (int i = 0; i < n; ++i)
        *(a + i) = rand() % 100 - 50;
}

// Удаление count элементов, начиная с номера start (нумерация с 1)
bool deleteElements(int* a, int& n, int start, int count)
{
    if (count < 0 || start < 1 || start > n || start + count - 1 > n)
        return false;
    if (count == 0)
        return true;

    for (int i = start - 1; i + count < n; ++i)
        *(a + i) = *(a + i + count);
    n -= count;
    return true;
}

// Добавление count случайных элементов в конец массива
bool addElements(int* a, int& n, int count)
{
    if (count < 0 || n + count > MAX_SIZE)
        return false;
    for (int i = 0; i < count; ++i)
        *(a + n + i) = rand() % 100 - 50;
    n += count;
    return true;
}

// Перестановка: перевернуть массив
void reverseArray(int* a, int n)
{
    for (int i = 0, j = n - 1; i < j; ++i, --j)
    {
        int temp = *(a + i);
        *(a + i) = *(a + j);
        *(a + j) = temp;
    }
}

// Линейный поиск первого отрицательного элемента.
// Возвращает индекс (с 0) или -1, comparisons — число сравнений.
int findFirstNegative(const int* a, int n, int& comparisons, int& value)
{
    comparisons = 0;
    for (int i = 0; i < n; ++i)
    {
        ++comparisons;
        if (*(a + i) < 0)
        {
            value = *(a + i);
            return i;
        }
    }
    value = 0;
    return -1;
}

// Сортировка методом простого обмена (по возрастанию)
void exchangeSort(int* a, int n)
{
    for (int i = 1; i < n; ++i)
    {
        for (int j = n - 1; j >= i; --j)
        {
            if (*(a + j) < *(a + j - 1))
            {
                int temp = *(a + j);
                *(a + j) = *(a + j - 1);
                *(a + j - 1) = temp;
            }
        }
    }
}

// Дихотомический (бинарный) поиск элемента в отсортированном массиве.
// Возвращает индекс (с 0) или -1, comparisons — число сравнений.
int binarySearch(const int* a, int n, int target, int& comparisons)
{
    comparisons = 0;
    int left = 0, right = n - 1;
    while (left <= right)
    {
        int middle = (left + right) / 2;
        ++comparisons;
        if (*(a + middle) == target)
            return middle;
        if (*(a + middle) < target)
            left = middle + 1;
        else
            right = middle - 1;
    }
    return -1;
}

int main()
{
    setlocale(LC_ALL, ".65001");
    srand(22); // фиксированное зерно для воспроизводимости тестов

    int mas[MAX_SIZE];
    int n;
    cout << "Введите реальный размер массива n (1.." << MAX_SIZE << "): ";
    cin >> n;
    if (n < 1 || n > MAX_SIZE)
    {
        cout << "Ошибка: недопустимый размер массива.\n";
        return 1;
    }

    fillRandom(mas, n);

    cout << "\nИсходный массив (" << n << " элементов):\n";
    printArray(mas, n);
    cout << "\n";

    // 1. Удаление N элементов, начиная с номера K
    int delCount, delStart;
    cout << "\nУдаление: введите N (сколько элементов удалить) и K (номер, начиная с 1): ";
    cin >> delCount >> delStart;
    if (deleteElements(mas, n, delStart, delCount))
    {
        cout << "Удалено " << delCount << " элементов, начиная с номера " << delStart << ".\n";
        cout << "Массив после удаления (" << n << " элементов):\n";
        printArray(mas, n);
        cout << "\n";
    }
    else
    {
        cout << "Ошибка: невозможно удалить " << delCount
             << " элементов, начиная с номера " << delStart
             << " (в массиве " << n << " элементов).\n";
    }

    // 2. Добавление K элементов в конец массива
    int addCount;
    cout << "\nДобавление: введите K (сколько элементов добавить в конец): ";
    cin >> addCount;
    if (addElements(mas, n, addCount))
    {
        cout << "Добавлено " << addCount << " элементов в конец массива.\n";
        cout << "Массив после добавления (" << n << " элементов):\n";
        printArray(mas, n);
        cout << "\n";
    }
    else
    {
        cout << "Ошибка: невозможно добавить " << addCount
             << " элементов (превышен размер " << MAX_SIZE << ").\n";
    }

    // 3. Перестановка: перевернуть массив
    reverseArray(mas, n);
    cout << "\nМассив после перестановки (перевёрнут):\n";
    printArray(mas, n);
    cout << "\n";

    // 4. Поиск первого отрицательного элемента (линейный поиск)
    int comparisons, firstNegative;
    int index = findFirstNegative(mas, n, comparisons, firstNegative);
    if (index >= 0)
        cout << "\nПервый отрицательный элемент: " << firstNegative
             << " (номер " << index + 1 << "), сравнений: " << comparisons << "\n";
    else
        cout << "\nОтрицательных элементов нет, сравнений: " << comparisons << "\n";

    // 5. Сортировка простым обменом
    exchangeSort(mas, n);
    cout << "\nМассив после сортировки простым обменом:\n";
    printArray(mas, n);
    cout << "\n";

    // 6. Поиск в отсортированном массиве (бинарный поиск)
    if (index >= 0)
    {
        int binComparisons = 0;
        int binIndex = binarySearch(mas, n, firstNegative, binComparisons);
        cout << "\nБинарный поиск значения " << firstNegative << ": ";
        if (binIndex >= 0)
            cout << "найден по номеру " << binIndex + 1
                 << ", сравнений: " << binComparisons << "\n";
        else
            cout << "не найден, сравнений: " << binComparisons << "\n";
    }
    else
    {
        cout << "\nВ отсортированном массиве нечего искать: отрицательных элементов не было.\n";
    }

    return 0;
}
