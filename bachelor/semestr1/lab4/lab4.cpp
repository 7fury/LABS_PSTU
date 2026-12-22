#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <clocale>
#include <limits>

using namespace std;

const int MAX_SIZE = 100;
const int MAX_ROWS = 20;
const int MAX_COLS = 20;

// Эмуляция функций gets/puts для ввода-вывода строк
char* myGets(char* s, int size)
{
    cin.getline(s, size);
    return s;
}

int myPuts(const char* s)
{
    cout << s;
    return 1;
}

void printArray(const int* a, int n)
{
    if (n <= 0)
    {
        cout << "(массив пуст)";
        return;
    }
    for (int i = 0; i < n; ++i)
        cout << a[i] << ' ';
}

void fillArray(int* a, int n)
{
    for (int i = 0; i < n; ++i)
        a[i] = rand() % 61 - 30; // [-30; 30]
}

// Одномерный массив: удалить все элементы, равные минимальному
// среди элементов с нечетными номерами: a[1], a[3], ..., a[2n-1].
void removeEqualMinOdd(int* a, int& size)
{
    if (size <= 0)
        return;

    int minOdd = a[0];
    for (int i = 2; i < size; i += 2) // 1-базовые номера 3,5,... -> индексы 2,4,...
        if (a[i] < minOdd)
            minOdd = a[i];

    int write = 0;
    for (int i = 0; i < size; ++i)
        if (a[i] != minOdd)
            a[write++] = a[i];
    size = write;

    cout << "\nМинимальный среди элементов с нечётными номерами = " << minOdd << "\n";
    cout << "Удалены все элементы, равные " << minOdd << ".\n";
}

void printMatrix(const int a[][MAX_COLS], int rows, int cols)
{
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
            cout << setw(5) << a[i][j];
        cout << '\n';
    }
}

void fillMatrix(int a[][MAX_COLS], int rows, int cols)
{
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            a[i][j] = rand() % 41 - 20; // [-20; 20]
}

// Двумерный массив: перевернуть все четные столбцы
// (нумерация столбцов с 1: 2, 4, 6, ...).
void reverseEvenColumns(int a[][MAX_COLS], int rows, int cols)
{
    for (int j = 1; j < cols; j += 2) // индексы 1,3,5,... = чётные номера
    {
        for (int i = 0, k = rows - 1; i < k; ++i, --k)
        {
            int temp = a[i][j];
            a[i][j] = a[k][j];
            a[k][j] = temp;
        }
    }
}

bool isVowel(unsigned int cp)
{
    // Латинские гласные
    if (cp < 128)
    {
        char c = static_cast<char>(tolower(static_cast<int>(cp)));
        return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' || c == 'y';
    }
    // Русские гласные (строчные и прописные, включая ё)
    switch (cp)
    {
    case 0x430: case 0x435: case 0x451: case 0x438: case 0x43E:
    case 0x443: case 0x44B: case 0x44D: case 0x44E: case 0x44F:
    case 0x410: case 0x415: case 0x401: case 0x418: case 0x41E:
    case 0x423: case 0x42B: case 0x42D: case 0x42E: case 0x42F:
        return true;
    default:
        return false;
    }
}

// Удалить все гласные буквы из строки (UTF-8)
void removeVowels(char* s)
{
    int len = static_cast<int>(strlen(s));
    int write = 0;
    for (int i = 0; i < len; )
    {
        unsigned char c = static_cast<unsigned char>(s[i]);
        int charLen = 1;
        unsigned int cp = c;
        if ((c & 0xE0) == 0xC0)
        {
            charLen = 2;
            cp = ((c & 0x1F) << 6) | (static_cast<unsigned char>(s[i + 1]) & 0x3F);
        }
        else if ((c & 0xF0) == 0xE0)
        {
            charLen = 3;
            cp = ((c & 0x0F) << 12) |
                 ((static_cast<unsigned char>(s[i + 1]) & 0x3F) << 6) |
                 (static_cast<unsigned char>(s[i + 2]) & 0x3F);
        }
        else if ((c & 0xF8) == 0xF0)
        {
            charLen = 4;
        }

        if (!isVowel(cp))
        {
            for (int k = 0; k < charLen; ++k)
                s[write++] = s[i + k];
        }
        i += charLen;
    }
    s[write] = '\0';
}

int main()
{
    setlocale(LC_ALL, ".65001");
    srand(22); // фиксированное зерно для воспроизводимости

    // ---------------- Задача 1. Одномерный массив ----------------
    int n;
    cout << "===== Задача 1. Одномерный массив =====\n";
    cout << "Введите n (размер массива будет 2n): ";
    cin >> n;
    if (n < 1 || 2 * n > MAX_SIZE)
    {
        cout << "Ошибка: n должно быть от 1 до " << MAX_SIZE / 2 << ".\n";
        return 1;
    }

    int a[MAX_SIZE];
    int size = 2 * n;
    fillArray(a, size);
    cout << "Исходный массив (" << size << " элементов):\n";
    printArray(a, size);
    cout << "\n";

    removeEqualMinOdd(a, size);
    cout << "Массив после удаления (" << size << " элементов):\n";
    printArray(a, size);
    cout << "\n";

    // ---------------- Задача 2. Двумерный массив ----------------
    int rows, cols;
    cout << "\n===== Задача 2. Двумерный массив =====\n";
    cout << "Введите количество строк и столбцов (rows cols): ";
    cin >> rows >> cols;
    if (rows < 1 || rows > MAX_ROWS || cols < 1 || cols > MAX_COLS)
    {
        cout << "Ошибка: размеры матрицы вне допустимого диапазона.\n";
        return 1;
    }

    int matrix[MAX_ROWS][MAX_COLS];
    fillMatrix(matrix, rows, cols);
    cout << "Исходная матрица " << rows << "x" << cols << ":\n";
    printMatrix(matrix, rows, cols);

    reverseEvenColumns(matrix, rows, cols);
    cout << "Матрица после переворота чётных столбцов:\n";
    printMatrix(matrix, rows, cols);

    // ---------------- Задача 3. Строка ----------------
    cout << "\n===== Задача 3. Обработка строки =====\n";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    char str[256];
    cout << "Введите строку: ";
    myGets(str, 256);
    cout << "Исходная строка: ";
    myPuts(str);
    cout << "\n";
    removeVowels(str);
    cout << "Строка без гласных: ";
    myPuts(str);
    cout << "\n";

    return 0;
}
