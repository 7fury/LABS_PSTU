// Задача 2. Сумма элементов массива с помощью указателей

#include <iostream>
#include <clocale>

using namespace std;

const int MAX_SIZE = 100;

// Идём по массиву указателем p от начала до a + n
int sumArray(const int* a, int n)
{
    int sum = 0;

    for (const int* p = a; p < a + n; ++p)
        sum += *p;

    return sum;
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

    cout << "Сумма элементов = " << sumArray(a, n) << endl;

    return 0;
}
