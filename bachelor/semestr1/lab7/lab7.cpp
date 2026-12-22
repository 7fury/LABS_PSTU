#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdarg>
#include <clocale>

using namespace std;

// ---------- Задание 1. Функция с умалчиваемыми параметрами ----------

struct Point
{
    double x;
    double y;
};

// Расстояние между точками a и b. Параметры b и label имеют значения
// по умолчанию, поэтому их можно опускать только справа налево.
double printDistance(Point a, Point b = {0.0, 0.0},
                     const char* label = "Расстояние")
{
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    double dist = sqrt(dx * dx + dy * dy);
    cout << label << ": (" << a.x << "; " << a.y << ") и ("
         << b.x << "; " << b.y << ") = " << fixed << setprecision(6)
         << dist << "\n";
    return dist;
}

// ---------- Задание 2. Функция с переменным числом параметров ----------

// Максимальный элемент списка из count вещественных параметров.
double maxInList(int count, ...)
{
    va_list args;
    va_start(args, count);
    double result = va_arg(args, double);
    for (int i = 1; i < count; ++i)
    {
        double value = va_arg(args, double);
        if (value > result)
            result = value;
    }
    va_end(args);
    return result;
}

// ---------- Задание 3. Перегруженные функции поиска ----------

int findElement(const char* arr, int n, char key)
{
    for (int i = 0; i < n; ++i)
        if (arr[i] == key)
            return i;
    return -1;
}

int findElement(const int* arr, int n, int key)
{
    for (int i = 0; i < n; ++i)
        if (arr[i] == key)
            return i;
    return -1;
}

int findElement(const double* arr, int n, double key)
{
    for (int i = 0; i < n; ++i)
        if (fabs(arr[i] - key) < 1e-9)
            return i;
    return -1;
}

// ---------- Задание 4. Шаблон функции поиска ----------

template <typename T>
int findElementTemplate(const T* arr, int n, const T& key)
{
    for (int i = 0; i < n; ++i)
        if (arr[i] == key)
            return i;
    return -1;
}

// Явное инстанцирование шаблона для требуемых типов.
template int findElementTemplate<char>(const char*, int, const char&);
template int findElementTemplate<int>(const int*, int, const int&);
template int findElementTemplate<double>(const double*, int, const double&);

// ---------- Задание 5. Метод половинного деления ----------

typedef double (*Equation)(double);

double equation(double x)
{
    return exp(x) - exp(-x) - 2.0;
}

// Решение уравнения f(x) = 0 на отрезке [a; b] методом половинного деления.
// Указатель на функцию передаётся параметром f.
double bisection(Equation f, double a, double b, double eps, int& iterations)
{
    iterations = 0;
    double fa = f(a);
    double fb = f(b);
    if (fa * fb > 0.0)
        return NAN;

    while (fabs(b - a) > eps && iterations < 1000)
    {
        double mid = (a + b) / 2.0;
        double fm = f(mid);
        ++iterations;
        if (fa * fm <= 0.0)
        {
            b = mid;
            fb = fm;
        }
        else
        {
            a = mid;
            fa = fm;
        }
    }
    return (a + b) / 2.0;
}

void printSearchResult(const char* name, int index)
{
    if (index >= 0)
        cout << name << ": найден, индекс = " << index << "\n";
    else
        cout << name << ": не найден\n";
}

int main()
{
    setlocale(LC_ALL, ".65001");
    cout << fixed << setprecision(6);

    cout << "===== Задание 1. Функция с умалчиваемыми параметрами =====\n";
    // Все параметры заданы явно.
    printDistance({1.0, 2.0}, {4.0, 6.0}, "Явный вызов");
    // Опущен только последний параметр label.
    printDistance({3.0, 4.0}, {6.0, 8.0});
    // Опущены два последних параметра: b и label.
    printDistance({3.0, 4.0});
    // Частично опущены параметры: b задан, label по умолчанию.
    printDistance({0.0, 0.0}, {5.0, 12.0});

    cout << "\n===== Задание 2. Функция с переменным числом параметров =====\n";
    cout << "max(4.5, -2.0, 9.1) = " << maxInList(3, 4.5, -2.0, 9.1) << "\n";
    cout << "max(1.0, 2.0, 3.0, 4.0, 5.0) = "
         << maxInList(5, 1.0, 2.0, 3.0, 4.0, 5.0) << "\n";
    cout << "max(-7.5, -1.25, -3.0, -10.0) = "
         << maxInList(4, -7.5, -1.25, -3.0, -10.0) << "\n";

    cout << "\n===== Задание 3. Перегруженные функции поиска =====\n";
    char chars[] = {'a', 'b', 'c', 'd', 'e'};
    int ints[] = {10, 20, 30, 40, 50};
    double doubles[] = {1.5, 2.5, 3.5, 4.5, 5.5};

    printSearchResult("char 'd'", findElement(chars, 5, 'd'));
    printSearchResult("int 30", findElement(ints, 5, 30));
    printSearchResult("double 5.5", findElement(doubles, 5, 5.5));
    printSearchResult("char 'z'", findElement(chars, 5, 'z'));

    cout << "\n===== Задание 4. Шаблон функции поиска =====\n";
    printSearchResult("шаблон char 'c'",
                      findElementTemplate<char>(chars, 5, 'c'));
    printSearchResult("шаблон int 50",
                      findElementTemplate<int>(ints, 5, 50));
    printSearchResult("шаблон double 2.5",
                      findElementTemplate<double>(doubles, 5, 2.5));
    printSearchResult("шаблон int 99",
                      findElementTemplate<int>(ints, 5, 99));

    cout << "\n===== Задание 5. Метод половинного деления =====\n";
    cout << "Уравнение: e^x - e^(-x) - 2 = 0 на отрезке [0; 1]\n";
    int iterations = 0;
    double eps = 1e-4;
    double root = bisection(equation, 0.0, 1.0, eps, iterations);
    cout << "Найденный корень: " << root << "\n";
    cout << "Число итераций: " << iterations << "\n";
    cout << "Точное значение (asinh(1)): " << asinh(1.0) << "\n";
    cout << "Погрешность: " << fabs(root - asinh(1.0)) << "\n";
    cout << "Проверка f(root) = " << equation(root) << "\n";

    return 0;
}
