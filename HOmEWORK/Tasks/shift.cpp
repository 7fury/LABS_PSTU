// Циклический сдвиг массива вправо на k элементов.
#include <iostream>
#include <clocale>

using namespace std;

const int MAX_SIZE = 100;

int main()
{
    setlocale(LC_ALL, ".65001");

    int n;
    cout << "Введите размер массива: ";
    cin >> n;

    if (n <= 0 || n > MAX_SIZE)
    {
        cout << "Ошибка: размер должен быть от 1 до " << MAX_SIZE << "." << endl;
        return 1;
    }

    int a[MAX_SIZE];
    cout << "Введите " << n << " элементов: ";
    for (int i = 0; i < n; ++i)
        cin >> a[i];

    int k;
    cout << "Введите сдвиг k: ";
    cin >> k;

    k = ((k % n) + n) % n;

    int result[MAX_SIZE];
    for (int i = 0; i < n; ++i)
        result[(i + k) % n] = a[i];

    cout << "Результат: ";
    for (int i = 0; i < n; ++i)
        cout << result[i] << " ";

    cout << endl;
    return 0;
}
