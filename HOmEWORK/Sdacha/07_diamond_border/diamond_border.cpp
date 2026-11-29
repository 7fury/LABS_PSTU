// Задача 7. Нарисовать ромб: границы - единицы, внутри - нули.

#include <iostream>
#include <clocale>

using namespace std;

const int MAX_SIZE = 100;

// Удвоенное манхэттенское расстояние от центра матрицы до клетки (i, j)
int diamondDistance(int i, int j, int n, int m)
{
    int di = 2 * i - (n - 1);
    int dj = 2 * j - (m - 1);

    if (di < 0) di = -di;
    if (dj < 0) dj = -dj;

    return di + dj;
}

// Радиус самого большого ромба, который помещается в матрицу n x m
int maxDiamondRadius(int n, int m)
{
    int half = (n / 2 < m / 2) ? n / 2 : m / 2;

    return 2 * half;
}

// Граница ромба - это клетки с максимальным расстоянием от центра
void drawDiamondBorder(int a[][MAX_SIZE], int n, int m)
{
    int radius = maxDiamondRadius(n, m);
    int border = 0;

    // Находим фактическое максимальное расстояние внутри ромба
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
        {
            int d = diamondDistance(i, j, n, m);
            if (d <= radius && d > border)
                border = d;
        }

    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            if (diamondDistance(i, j, n, m) == border)
                a[i][j] = 1;
            else
                a[i][j] = 0;
        }
    }
}

void printMatrix(const int a[][MAX_SIZE], int n, int m)
{
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
            cout << a[i][j] << " ";

        cout << endl;
    }
}

int main()
{
    setlocale(LC_ALL, ".65001");

    int n, m;
    int a[MAX_SIZE][MAX_SIZE];

    cout << "Введите количество строк и столбцов: ";
    cin >> n >> m;

    if (n <= 0 || m <= 0 || n > MAX_SIZE || m > MAX_SIZE)
    {
        cout << "Ошибка: размеры должны быть от 1 до " << MAX_SIZE << endl;
        return 1;
    }

    drawDiamondBorder(a, n, m);

    cout << "\nРомб " << n << " x " << m << " (1 - граница, 0 - внутри):" << endl;
    printMatrix(a, n, m);

    return 0;
}
