// Задача 5. Копирование строки с помощью указателей

#include <iostream>
#include <clocale>

using namespace std;

const int MAX_LEN = 256;

// Копируем символы, пока не встретим '\0'
void copyString(char* dest, const char* src)
{
    while (*src != '\0')
    {
        *dest = *src;
        ++dest;
        ++src;
    }

    *dest = '\0';
}

// Длина строки тоже через указатель
int stringLength(const char* s)
{
    const char* p = s;

    while (*p != '\0')
        ++p;

    return static_cast<int>(p - s);
}

int main()
{
    setlocale(LC_ALL, ".65001");

    char source[MAX_LEN];
    char copy[MAX_LEN];

    cout << "Введите строку: ";
    cin.getline(source, MAX_LEN);

    copyString(copy, source);

    cout << "Исходная строка: " << source << endl;
    cout << "Копия:           " << copy << endl;
    cout << "Длина строки:    " << stringLength(source) << endl;

    return 0;
}
