#include <iostream>
#include <iomanip>
#include <cmath>
#include <clocale>
#include <limits>

using namespace std;

// Задание 1, пункт 4:
// f(x) = 2^(-x) * sqrt(x + |x|^(1/4))
double f4(double x)
{
    return pow(2.0, -x) * sqrt(x + pow(fabs(x), 0.25));
}

// Проверка области определения f(x): подкоренное выражение должно быть >= 0.
bool f4Defined(double x)
{
    return x + pow(fabs(x), 0.25) >= 0.0;
}

// Задание 3: вычисление выражения с промежуточными переменными
// ((a-b)^3 - a^3) / (3*a*b^2 - b^3 - 3*a^2*b)
template <typename T>
T calculateExpression(T a, T b)
{
    T c = a * a * a;             // a^3
    T d = static_cast<T>(3) * a * a * b; // 3*a^2*b
    T e = static_cast<T>(3) * a * b * b; // 3*a*b^2
    T f = b * b * b;             // b^3
    T diff = a - b;
    T numerator = diff * diff * diff - c;
    T denominator = e - f - d;
    return numerator / denominator;
}

int main()
{
    setlocale(LC_ALL, ".65001");
    cout << fixed << setprecision(10);

    cout << "===== ЗАДАНИЕ 1. Выражения с операциями языка C++ =====\n";
    int n, m;
    cout << "Введите n и m: ";
    if (!(cin >> n >> m))
    {
        cout << "Ошибка ввода n, m.\n";
        return 1;
    }

    cout << "\nИсходные значения: n = " << n << ", m = " << m << "\n";

    // 1) n++ * m
    {
        int n1 = n, m1 = m;
        int result = n1++ * m1;
        cout << "1) n++*m: тип int, значение = " << result
             << " (после вычисления n = " << n1 << ", m = " << m1 << ")\n";
    }

    // 2) n++ < m
    {
        int n1 = n, m1 = m;
        bool result = n1++ < m1;
        cout << "2) n++<m: тип bool, значение = " << boolalpha << result
             << " (после вычисления n = " << n1 << ", m = " << m1 << ")\n";
    }

    // 3) --m > n
    {
        int n1 = n, m1 = m;
        bool result = --m1 > n1;
        cout << "3) --m>n: тип bool, значение = " << boolalpha << result
             << " (после вычисления n = " << n1 << ", m = " << m1 << ")\n";
    }
    cout << noboolalpha;

    // 4) f(x) = 2^(-x) * sqrt(x + |x|^(1/4))
    cout << "\n4) f(x) = 2^(-x) * sqrt(x + |x|^(1/4))\n";
    int xCount;
    cout << "Введите количество значений x: ";
    cin >> xCount;
    double x;
    for (int i = 0; i < xCount; ++i)
    {
        cout << "Введите x: ";
        cin >> x;
        if (!f4Defined(x))
        {
            cout << "x = " << x << ": выражение не может быть вычислено "
                 << "(подкоренное выражение отрицательно)\n";
        }
        else
        {
            cout << "x = " << x << ": f(x) = " << f4(x) << "\n";
        }
    }

    cout << "\n===== ЗАДАНИЕ 2. Принадлежность точки области =====\n";
    int pointCount;
    cout << "Введите количество проверяемых точек: ";
    cin >> pointCount;
    for (int i = 0; i < pointCount; ++i)
    {
        double x1, y1;
        cout << "Точка " << i + 1 << ": введите x1 и y1: ";
        cin >> x1 >> y1;

        // Область — четырехугольник с вершинами (-7;0), (0;5), (3;0), (0;-5).
        // Верхняя граница: min(5*(x+7)/7, 5*(3-x)/3), нижняя — симметрична.
        double top = min((5.0 / 7.0) * (x1 + 7.0), (5.0 / 3.0) * (3.0 - x1));
        bool inside = (x1 >= -7.0) && (x1 <= 3.0) && (fabs(y1) <= top);
        cout << "  (" << x1 << "; " << y1 << ") -> " << boolalpha << inside << "\n";
    }
    cout << noboolalpha;

    cout << "\n===== ЗАДАНИЕ 3. Вычисление выражения в float и double =====\n";
    double aDouble = 100.0, bDouble = 0.001;
    float aFloat = 100.0f, bFloat = 0.001f;

    double resDouble = calculateExpression(aDouble, bDouble);
    float resFloat = calculateExpression(aFloat, bFloat);

    cout << "double: ((a-b)^3 - a^3) / (3*a*b^2 - b^3 - 3*a^2*b) = " << resDouble << "\n";
    cout << "float : ((a-b)^3 - a^3) / (3*a*b^2 - b^3 - 3*a^2*b) = " << static_cast<double>(resFloat) << "\n";
    cout << "Точное (математическое) значение: 1\n";
    cout << "Погрешность double: " << fabs(resDouble - 1.0) << "\n";
    cout << "Погрешность float : " << fabs(static_cast<double>(resFloat) - 1.0) << "\n";

    return 0;
}
