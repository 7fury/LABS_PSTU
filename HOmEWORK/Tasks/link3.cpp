// Указатели p и q и ссылка r: проследим, какие переменные меняются.
#include <iostream>
#include <clocale>

using namespace std;

int main()
{
    setlocale(LC_ALL, ".65001");

    int a = 4, b = 9;
    int* p = &a;   // p -> a
    int* q = p;    // q -> a
    int& r = *p;   // r — ссылка на a

    p = &b;        // p -> b
    *q += *p;      // a += b  -> a = 13 (r = 13)
    *p = r - 3;    // b = a - 3 -> b = 10
    q = p;         // q -> b
    *q += r;       // b += a  -> b = 23

    cout << a << " " << b << " " << r << endl;
    // Результат: 13 23 13
    // В конце p и q указывают на b, а r остаётся ссылкой на a.
    return 0;
}
