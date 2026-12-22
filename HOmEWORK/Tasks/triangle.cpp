// Треугольник из звёзд: строки длиной 1, 3, 5, ... до n.
// Если введено чётное n, треугольник не строится.
#include <iostream>
#include <clocale>

using namespace std;

int main()
{
    setlocale(LC_ALL, ".65001");

    int n;
    cout << "Введите нечётный размер треугольника: ";
    cin >> n;

    if (n <= 0)
    {
        cout << "Ошибка: размер должен быть положительным." << endl;
        return 1;
    }

    if (n % 2 == 0)
    {
        cout << "n - чётное, треугольник не строится." << endl;
        return 0;
    }

    for (int i = 1; i <= n; i += 2)
    {
        for (int j = 0; j < (n - i) / 2; ++j)
            cout << ' ';

        for (int k = 0; k < i; ++k)
            cout << '*';

        cout << endl;
    }

    return 0;
}
