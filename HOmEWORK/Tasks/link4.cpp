// Две ссылки на одну переменную и независимая копия.
#include <iostream>
#include <clocale>

using namespace std;

int main()
{
    setlocale(LC_ALL, ".65001");

    int a = 5, b = 8;
    int& r = a;   // r -> a
    int& s = a;   // s -> a
    int copy = a; // copy = 5 (отдельная переменная)

    r = b;        // a = 8
    s += 2;       // a = 10
    b = copy;     // b = 5

    cout << a << " " << b << " " << r << " " << s << " " << copy << endl;
    // Результат: 10 5 10 10 5
    // copy не изменяется: r и s влияют только на a.
    return 0;
}
