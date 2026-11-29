// Задача 1. Обмен значений двух переменных с помощью указателей

#include <iostream>
#include <clocale>

using namespace std;

// Меняем значения по адресам, которые пришли в указателях
void swapValues(int* a, int* b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main()
{
    setlocale(LC_ALL, ".65001");

    int x, y;

    cout << "Введите два целых числа: ";
    cin >> x >> y;

    cout << "До обмена:    x = " << x << ", y = " << y << endl;

    swapValues(&x, &y);

    cout << "После обмена: x = " << x << ", y = " << y << endl;

    return 0;
}
