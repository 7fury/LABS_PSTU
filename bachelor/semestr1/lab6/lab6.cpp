#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <clocale>
#include <limits>

using namespace std;

// ---------- Структура и массив структур ----------

struct date
{
    int day;
    char* month;
    int year;
};

char* copyString(const char* source)
{
    char* result = new char[strlen(source) + 1];
    strcpy(result, source);
    return result;
}

void printDate(const date& d)
{
    cout << setw(2) << setfill('0') << d.day << " " << d.month
         << " " << d.year << setfill(' ') << "\n";
}

date* formDates(int n)
{
    date* arr = new date[n];
    for (int i = 0; i < n; ++i)
    {
        char monthBuffer[64];
        cout << "Запись " << i + 1 << ": день, месяц (словом), год: ";
        cin >> arr[i].day >> monthBuffer >> arr[i].year;
        arr[i].month = copyString(monthBuffer);
    }
    return arr;
}

void printDates(const date* arr, int n)
{
    if (arr == nullptr || n == 0)
    {
        cout << "  (массив пуст)\n";
        return;
    }
    for (int i = 0; i < n; ++i)
        printDate(arr[i]);
}

bool isWinter(const char* month)
{
    return strcmp(month, "декабрь") == 0 ||
           strcmp(month, "январь") == 0 ||
           strcmp(month, "февраль") == 0;
}

// Поиск зимних дат после 2000 года. Результат (новый массив и его размер)
// возвращается через выходные параметры.
void findWinterAfter2000(const date* arr, int n,
                         date*& result, int& foundCount)
{
    foundCount = 0;
    result = nullptr;
    if (arr == nullptr)
        return;

    for (int i = 0; i < n; ++i)
        if (isWinter(arr[i].month) && arr[i].year > 2000)
            ++foundCount;

    if (foundCount == 0)
        return;

    result = new date[foundCount];
    int k = 0;
    for (int i = 0; i < n; ++i)
        if (isWinter(arr[i].month) && arr[i].year > 2000)
        {
            result[k].day = arr[i].day;
            result[k].year = arr[i].year;
            result[k].month = copyString(arr[i].month);
            ++k;
        }
}

void freeDates(date* arr, int n)
{
    if (arr == nullptr)
        return;
    for (int i = 0; i < n; ++i)
        delete[] arr[i].month;
    delete[] arr;
}

// ---------- Массив динамических строк ----------

char** formStrings(int n)
{
    char** arr = new char*[n];
    char buffer[512];
    for (int i = 0; i < n; ++i)
    {
        cout << "Строка " << i + 1 << ": ";
        cin >> ws; // пропустить переводы строк после предыдущего ввода
        cin.getline(buffer, sizeof(buffer));
        arr[i] = copyString(buffer);
    }
    return arr;
}

void printStrings(char** arr, int n)
{
    if (arr == nullptr || n == 0)
    {
        cout << "  (массив строк пуст)\n";
        return;
    }
    for (int i = 0; i < n; ++i)
        cout << setw(2) << i + 1 << ". " << arr[i] << "\n";
}

// Добавить K строк, начиная со строки с номером N (нумерация с 1;
// N = n + 1 соответствует добавлению в конец).
bool insertStrings(char**& arr, int& n, int K, int N)
{
    if (arr == nullptr || n == 0)
        return false;
    if (K <= 0 || N < 1 || N > n + 1)
        return false;

    char** newArr = new char*[n + K];
    char buffer[512];
    int dst = 0;

    for (int i = 0; i < N - 1; ++i)
        newArr[dst++] = arr[i];

    for (int i = 0; i < K; ++i)
    {
        cout << "Новая строка " << i + 1 << ": ";
        cin >> ws;
        cin.getline(buffer, sizeof(buffer));
        newArr[dst++] = copyString(buffer);
    }

    for (int i = N - 1; i < n; ++i)
        newArr[dst++] = arr[i];

    delete[] arr; // сами строки скопированы указателями и остаются в памяти
    arr = newArr;
    n += K;
    return true;
}

void freeStrings(char** arr, int n)
{
    if (arr == nullptr)
        return;
    for (int i = 0; i < n; ++i)
        delete[] arr[i];
    delete[] arr;
}

int main()
{
    setlocale(LC_ALL, ".65001");

    cout << "===== Задача 1. Массив структур date =====\n";
    int n;
    cout << "Введите количество дат: ";
    cin >> n;
    if (n <= 0)
    {
        cout << "Ошибка: количество должно быть положительным.\n";
        return 1;
    }

    date* dates = formDates(n);
    cout << "\nИсходный массив дат:\n";
    printDates(dates, n);

    date* found = nullptr;
    int foundCount = 0;
    findWinterAfter2000(dates, n, found, foundCount);
    cout << "\nНайденные зимние даты после 2000 года:\n";
    if (found == nullptr)
        cout << "  Требуемые элементы не найдены.\n";
    else
        printDates(found, foundCount);

    cout << "\n===== Задача 2. Массив динамических строк =====\n";
    int m;
    cout << "Введите количество строк: ";
    cin >> m;
    if (m <= 0)
    {
        freeDates(dates, n);
        freeDates(found, foundCount);
        cout << "Ошибка: количество должно быть положительным.\n";
        return 1;
    }

    char** strings = formStrings(m);
    cout << "\nИсходный массив строк:\n";
    printStrings(strings, m);

    int K, N;
    cout << "\nВведите K (сколько строк добавить) и N (с какого номера): ";
    cin >> K >> N;
    if (insertStrings(strings, m, K, N))
    {
        cout << "Строки добавлены. Новый массив:\n";
        printStrings(strings, m);
    }
    else
    {
        cout << "Ошибка: массив строк пуст либо параметры K, N недопустимы.\n";
    }

    freeStrings(strings, m);
    freeDates(dates, n);
    freeDates(found, foundCount);
    return 0;
}
