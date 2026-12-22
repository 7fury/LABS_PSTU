// Квадрат из звёзд размера n: граница из '*', внутри пробелы.
#include <iostream>
#include <clocale>

using namespace std;

int main()
{
    setlocale(LC_ALL, ".65001");

    int n;
    cout << "Введите размер квадрата: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Ошибка: размер должен быть положительным." << endl;
        return 1;
    }

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < n; ++j)
        {
            if (i == 0 || i == n - 1 || j == 0 || j == n - 1)
                cout << '*';
            else
                cout << ' ';
        }
        cout << endl;
    }

    return 0;
}
