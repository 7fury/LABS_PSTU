#include <iostream>
#include <iomanip>
#include <cmath>
#include <cstdarg>
#include <clocale>

using namespace std;

// ============================================================================
// Лабораторная работа: «Методы решения нелинейных уравнений».
// Вариант № 22 (таблица 19 методички, 5 подзадач):
//   1. Функция с умалчиваемыми параметрами: вычисление и печать расстояния
//      от точки с координатами x1, y1 до точки с координатами x2, y2.
//   2. Функция с переменным числом параметров: максимальный элемент
//      в списке параметров.
//   3. Перегруженные функции и шаблон функции: поиск заданного элемента
//      в массиве (char, int, double).
//   4. Уравнение e^x - e^(-x) - 2 = 0 на [0; 1] методом половинного деления;
//      уравнение передаётся в решатель как параметр с помощью указателя.
//      Дополнительно показаны метод Ньютона и метод простых итераций,
//      а также графическое отделение корня.
// Точное значение корня: x = ln(1 + sqrt(2)) = asinh(1) ≈ 0,8814.
// ============================================================================

const double EPS = 1e-4;
const double LAMBDA = -0.3;

// ============================================================================
// Задание 1. Структура «точка» и функция с умалчиваемыми параметрами
// ============================================================================

struct Point
{
    double x;
    double y;
};

// Расстояние между точками; по умолчанию вторая точка — начало координат.
double distanceBetween(const Point& a, const Point& b = Point{0.0, 0.0})
{
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return sqrt(dx * dx + dy * dy);
}

// Печать расстояния; по умолчанию вторая точка — (0; 0), заголовок — "d".
void printDistance(const Point& a, const Point& b = Point{0.0, 0.0},
                   const char* title = "d")
{
    cout << "  " << title << "(" << fixed << setprecision(2) << a.x << "; " << a.y
         << ", " << b.x << "; " << b.y << ") = "
         << setprecision(4) << distanceBetween(a, b) << "\n";
}

// ============================================================================
// Задание 2. Функция с переменным числом параметров
// ============================================================================

// Максимальный элемент среди count целых параметров.
int maxInList(int count, ...)
{
    va_list args;
    va_start(args, count);
    int best = va_arg(args, int);
    for (int i = 1; i < count; i++)
    {
        int value = va_arg(args, int);
        if (value > best)
            best = value;
    }
    va_end(args);
    return best;
}

// ============================================================================
// Задание 3. Перегруженные функции и шаблон функции: поиск в массиве
// ============================================================================

int searchElement(const char arr[], int n, char key)
{
    for (int i = 0; i < n; i++)
        if (arr[i] == key)
            return i;
    return -1;
}

int searchElement(const int arr[], int n, int key)
{
    for (int i = 0; i < n; i++)
        if (arr[i] == key)
            return i;
    return -1;
}

int searchElement(const double arr[], int n, double key)
{
    for (int i = 0; i < n; i++)
        if (fabs(arr[i] - key) < 1e-9)
            return i;
    return -1;
}

template <typename T>
int searchTemplate(const T arr[], int n, T key)
{
    for (int i = 0; i < n; i++)
        if (arr[i] == key)
            return i;
    return -1;
}

void printSearchResult(const char* name, int index)
{
    cout << "  " << name << ": ";
    if (index >= 0)
        cout << "найден, индекс " << index << "\n";
    else
        cout << "не найден (индекс -1)\n";
}

// ============================================================================
// Задание 4. Нелинейное уравнение e^x - e^(-x) - 2 = 0 на отрезке [0; 1]
// ============================================================================

// Исходная функция f(x) = e^x - e^(-x) - 2
double f(double x)
{
    return exp(x) - exp(-x) - 2.0;
}

// Первая производная f'(x) = e^x + e^(-x)
double df(double x)
{
    return exp(x) + exp(-x);
}

// Вторая производная f''(x) = e^x - e^(-x)
double d2f(double x)
{
    return exp(x) - exp(-x);
}

// Итерационная функция phi(x) = x + lambda * f(x)
double phi(double x, double lambda)
{
    return x + lambda * f(x);
}

// Производная итерационной функции phi'(x) = 1 + lambda * f'(x)
double dphi(double x, double lambda)
{
    return 1.0 + lambda * df(x);
}

// Таблица значений функции на отрезке [0; 1] для графического отделения корня
void printValueTable(double a, double b, int steps)
{
    cout << "\n4.1. Таблица значений функции и отделение корня на [" << a << "; " << b << "]\n";
    cout << "------------------------------------------------------------\n";
    cout << setw(4) << "i" << setw(10) << "x" << setw(16) << "f(x)" << "   Примечание\n";
    cout << "------------------------------------------------------------\n";

    double h = (b - a) / steps;
    double prevX = a;
    double prevF = f(a);
    cout << setw(4) << 0 << setw(10) << fixed << setprecision(4) << a
         << setw(16) << setprecision(6) << prevF << "\n";

    for (int i = 1; i <= steps; i++)
    {
        double x = a + h * i;
        if (i == steps)
            x = b;
        double fx = f(x);
        cout << setw(4) << i << setw(10) << fixed << setprecision(4) << x
             << setw(16) << setprecision(6) << fx;
        if (prevF * fx <= 0.0)
            cout << "   корень на [" << fixed << setprecision(4)
                 << prevX << "; " << x << "]";
        cout << "\n";
        prevX = x;
        prevF = fx;
    }
    cout << "------------------------------------------------------------\n";
}

// Метод половинного деления с пошаговым выводом.
// Уравнение передаётся как параметр с помощью указателя на функцию.
double bisection(double (*func)(double), double a, double b,
                 double eps, int& iterations)
{
    cout << "\n4.2. Метод половинного деления на [" << a << "; " << b
         << "], eps = " << eps << "\n";
    cout << "--------------------------------------------------------------------------------\n";
    cout << setw(4) << "N" << setw(10) << "a" << setw(10) << "b"
         << setw(10) << "mid" << setw(14) << "f(mid)" << "   Новый отрезок\n";
    cout << "--------------------------------------------------------------------------------\n";

    double fa = func(a);
    iterations = 0;

    while (fabs(b - a) > eps)
    {
        double mid = (a + b) / 2.0;
        double fm = func(mid);
        iterations++;

        cout << setw(4) << iterations
             << setw(10) << fixed << setprecision(5) << a
             << setw(10) << b
             << setw(10) << mid
             << setw(14) << setprecision(7) << fm;

        if (fa * fm <= 0.0)
        {
            b = mid;
            cout << "   [" << fixed << setprecision(5) << a << "; " << b << "]\n";
        }
        else
        {
            a = mid;
            fa = fm;
            cout << "   [" << fixed << setprecision(5) << a << "; " << b << "]\n";
        }
    }

    cout << "--------------------------------------------------------------------------------\n";
    return (a + b) / 2.0;
}

// Метод Ньютона с пошаговым выводом
double newton(double (*func)(double), double (*dfunc)(double),
              double x0, double eps, int& iterations)
{
    cout << "\n4.3. Метод Ньютона (касательных), x0 = " << x0
         << ", eps = " << eps << "\n";
    cout << "--------------------------------------------------------------------------------\n";
    cout << setw(4) << "N" << setw(12) << "x_n" << setw(14) << "f(x_n)"
         << setw(14) << "f'(x_n)" << setw(12) << "|x_n-x_(n-1)|\n";
    cout << "--------------------------------------------------------------------------------\n";

    double x = x0;
    iterations = 0;
    const int maxIterations = 100;

    do
    {
        double prev = x;
        x = prev - func(prev) / dfunc(prev);
        iterations++;

        cout << setw(4) << iterations
             << setw(12) << fixed << setprecision(6) << x
             << setw(14) << setprecision(7) << func(x)
             << setw(14) << setprecision(6) << dfunc(x)
             << setw(12) << setprecision(7) << fabs(x - prev) << "\n";

        if (fabs(x - prev) <= eps)
            break;
    } while (iterations < maxIterations);

    cout << "--------------------------------------------------------------------------------\n";
    return x;
}

// Метод простых итераций с параметром lambda и пошаговым выводом
double simpleIteration(double x0, double lambda, double eps, int& iterations)
{
    cout << "\n4.4. Метод простых итераций: phi(x) = x + lambda*f(x), lambda = "
         << lambda << ", x0 = " << x0 << ", eps = " << eps << "\n";
    cout << "--------------------------------------------------------------------------------\n";
    cout << setw(4) << "N" << setw(12) << "x_n" << setw(14) << "x_(n+1)"
         << setw(12) << "|x_(n+1)-x_n|" << setw(12) << "phi'(x_n)" << "\n";
    cout << "--------------------------------------------------------------------------------\n";

    double x = x0;
    iterations = 0;
    const int maxIterations = 100;

    do
    {
        double next = phi(x, lambda);
        iterations++;

        cout << setw(4) << iterations
             << setw(12) << fixed << setprecision(6) << x
             << setw(14) << setprecision(6) << next
             << setw(12) << setprecision(7) << fabs(next - x)
             << setw(12) << setprecision(6) << dphi(x, lambda) << "\n";

        double diff = fabs(next - x);
        x = next;
        if (diff <= eps)
            break;
    } while (iterations < maxIterations);

    cout << "--------------------------------------------------------------------------------\n";
    return x;
}

int main()
{
    setlocale(LC_ALL, ".65001");

    cout << "========== Лабораторная работа: функции и нелинейные уравнения (вариант 22) ==========\n";

    // ------------------------------------------------------------------
    // Задание 1. Функция с умалчиваемыми параметрами
    // ------------------------------------------------------------------
    cout << "\n1. Функция с умалчиваемыми параметрами: расстояние между точками\n";
    Point p1{3.0, 4.0};
    Point p2{6.0, 8.0};
    Point p3{0.0, 5.0};
    cout << "1.1. Все параметры заданы явно:\n";
    printDistance(p1, p2, "Расстояние");
    cout << "1.2. Второй и третий параметры опущены (точка по умолчанию (0; 0)):\n";
    printDistance(p1);
    cout << "1.3. Часть параметров задана явно, часть опущена (заголовок по умолчанию):\n";
    printDistance(p1, p3);

    // ------------------------------------------------------------------
    // Задание 2. Функция с переменным числом параметров
    // ------------------------------------------------------------------
    cout << "\n2. Функция с переменным числом параметров: максимальный элемент\n";
    cout << "  maxInList(3, 12, 45, 7) = " << maxInList(3, 12, 45, 7) << "\n";
    cout << "  maxInList(5, -4, 18, 3, 25, 9) = " << maxInList(5, -4, 18, 3, 25, 9) << "\n";
    cout << "  maxInList(7, 11, 2, 30, 4, 19, 7, 15) = "
         << maxInList(7, 11, 2, 30, 4, 19, 7, 15) << "\n";

    // ------------------------------------------------------------------
    // Задание 3. Перегруженные функции и шаблон функции
    // ------------------------------------------------------------------
    cout << "\n3. Перегруженные функции и шаблон функции: поиск элемента в массиве\n";
    char charArray[] = {'a', 'b', 'c', 'd'};
    int intArray[] = {4, 8, 15, 16, 23, 42};
    double doubleArray[] = {1.5, 2.5, 3.5, 4.5};

    cout << "3.1. Перегруженные функции:\n";
    printSearchResult("char:  поиск 'c' в {a,b,c,d}", searchElement(charArray, 4, 'c'));
    printSearchResult("char:  поиск 'z' в {a,b,c,d}", searchElement(charArray, 4, 'z'));
    printSearchResult("int:   поиск 23 в {4,8,15,16,23,42}", searchElement(intArray, 6, 23));
    printSearchResult("int:   поиск 5 в {4,8,15,16,23,42}", searchElement(intArray, 6, 5));
    printSearchResult("double: поиск 3.5 в {1.5,2.5,3.5,4.5}",
                      searchElement(doubleArray, 4, 3.5));
    printSearchResult("double: поиск 9.5 в {1.5,2.5,3.5,4.5}",
                      searchElement(doubleArray, 4, 9.5));

    cout << "3.2. Шаблон функции searchTemplate<T>:\n";
    printSearchResult("char:  поиск 'd' в {a,b,c,d}", searchTemplate(charArray, 4, 'd'));
    printSearchResult("int:   поиск 42 в {4,8,15,16,23,42}",
                      searchTemplate(intArray, 6, 42));
    printSearchResult("double: поиск 1.5 в {1.5,2.5,3.5,4.5}",
                      searchTemplate(doubleArray, 4, 1.5));

    // ------------------------------------------------------------------
    // Задание 4. Решение уравнения методом половинного деления
    // (и дополнительно методами Ньютона и простых итераций)
    // ------------------------------------------------------------------
    const double a = 0.0;
    const double b = 1.0;
    const double exact = asinh(1.0);
    const double x0Newton = 1.0;
    const double x0Iteration = 0.5;

    cout << "\n4. Нелинейное уравнение: e^x - e^(-x) - 2 = 0 (вариант 22)\n";
    cout << "Отрезок изоляции корня: [0; 1]\n";
    cout << "Точное значение: x = ln(1 + sqrt(2)) = asinh(1) = "
         << fixed << setprecision(6) << exact << "\n";
    cout << fixed << setprecision(6);
    cout << "f(0) = " << f(a) << ", f(1) = " << f(b)
         << " — знаки противоположны, корень существует.\n";
    cout << "f'(x) = e^x + e^(-x) > 0 на [0; 1] — функция возрастает.\n";
    cout << "f''(x) = e^x - e^(-x) >= 0 на [0; 1] — функция выпукла вниз.\n";
    cout << "f'(0) = " << df(a) << ", f'(1) = " << df(b) << "\n";
    cout << "f''(0) = " << d2f(a) << ", f''(1) = " << d2f(b) << "\n";

    printValueTable(a, b, 10);

    double fa = f(a);
    double fb = f(b);
    cout << "\nПроверка выбора начального приближения для метода Ньютона:\n";
    cout << "f(0)*f''(0) = " << fa * d2f(a) << " (<= 0)\n";
    cout << "f(1)*f''(1) = " << fb * d2f(b) << " (> 0) — выбираем x0 = 1.\n";

    cout << "\nПроверка сходимости метода итераций при lambda = " << LAMBDA << ":\n";
    cout << "phi'(0) = 1 + lambda*f'(0) = " << dphi(a, LAMBDA) << "\n";
    cout << "phi'(1) = 1 + lambda*f'(1) = " << dphi(b, LAMBDA) << "\n";
    cout << "|phi'(x)| < 1 на [0; 1], следовательно, итерации сходятся.\n";

    int iterBisection = 0;
    double rootBisection = bisection(f, a, b, EPS, iterBisection);

    int iterNewton = 0;
    double rootNewton = newton(f, df, x0Newton, EPS, iterNewton);

    int iterIteration = 0;
    double rootIteration = simpleIteration(x0Iteration, LAMBDA, EPS, iterIteration);

    cout << "\n================ ИТОГОВЫЕ РЕЗУЛЬТАТЫ (eps = " << EPS << ") ================\n";
    cout << "Точное значение корня: " << exact << "\n";
    cout << "Метод половинного деления: x = " << rootBisection
         << ", итераций: " << iterBisection
         << ", погрешность: " << fabs(rootBisection - exact) << "\n";
    cout << "Метод Ньютона (x0 = " << x0Newton << "): x = " << rootNewton
         << ", итераций: " << iterNewton
         << ", погрешность: " << fabs(rootNewton - exact) << "\n";
    cout << "Метод итераций (lambda = " << LAMBDA << ", x0 = " << x0Iteration
         << "): x = " << rootIteration
         << ", итераций: " << iterIteration
         << ", погрешность: " << fabs(rootIteration - exact) << "\n";
    cout << "Проверка: f(x_Ньютона) = " << f(rootNewton)
         << ", f(x_итераций) = " << f(rootIteration) << "\n";

    return 0;
}
