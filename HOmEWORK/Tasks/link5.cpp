// Указатель, ссылка и копия: вычисляем итоговые значения переменных.
#include <iostream>
#include <clocale>

using namespace std;

int main()
{
    setlocale(LC_ALL, ".65001");

    int a = 2, b = 5, c = 8;
    int* p = &a;   // p -> a
    int& r = a;    // r -> a
    int copy = *p; // copy = 2

    *p = b;        // a = 5
    p = &c;        // p -> c
    r = *p;        // a = 8
    *p = b + copy; // c = 5 + 2 = 7
    p = &b;        // p -> b
    *p = r - copy; // b = 8 - 2 = 6
    r++;           // a = 9

    cout << a << " " << b << " " << c << " " << copy << endl;
    // Результат: 9 6 7 2
    // В конце p указывает на b, r остаётся ссылкой на a.
    return 0;
}
