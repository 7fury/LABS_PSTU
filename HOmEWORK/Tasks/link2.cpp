// Сравнение указателя и обычной копии значения.
#include <iostream>
#include <clocale>

using namespace std;

int main()
{
    setlocale(LC_ALL, ".65001");

    int a = 12;
    int* ptr = &a;   // ptr указывает на a
    int copy = *ptr; // copy = 12 (независимая копия)

    (*ptr)++;        // a = 13

    cout << a << " " << copy << endl;
    // Результат: 13 12
    // copy хранит только значение на момент инициализации и не меняется.
    // *ptr — разыменование, дающее доступ к самой переменной a.
    return 0;
}
