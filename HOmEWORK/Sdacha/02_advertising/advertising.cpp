// Задача 2. Доход от показа рекламы на веб-сайте

#include <iostream>
#include <iomanip>
#include <clocale>

using namespace std;

struct Advertising
{
    int shown;            // сколько объявлений показано посетителям
    double clickPercent;  // сколько процентов посетителей нажали на объявление
    double avgPerClick;   // средний заработок за каждое нажатие
};

// Сначала считаем количество нажатий, затем умножаем на заработок за нажатие.
// Фактически доход = показано * (процент / 100) * заработок за нажатие.
double calculateIncome(const Advertising& ad)
{
    double clicks = ad.shown * ad.clickPercent / 100.0;

    return clicks * ad.avgPerClick;
}

int main()
{
    setlocale(LC_ALL, ".65001");

    Advertising ad;

    cout << "Сколько объявлений показано посетителям: ";
    cin >> ad.shown;

    cout << "Сколько процентов посетителей нажали на объявление: ";
    cin >> ad.clickPercent;

    cout << "Средний заработок за одно нажатие (руб.): ";
    cin >> ad.avgPerClick;

    if (ad.shown < 0 || ad.clickPercent < 0 || ad.avgPerClick < 0)
    {
        cout << "Ошибка: значения не могут быть отрицательными." << endl;
        return 1;
    }

    double clicks = ad.shown * ad.clickPercent / 100.0;
    double income = calculateIncome(ad);

    cout << fixed << setprecision(2);
    cout << "\nПоказано объявлений: " << ad.shown << endl;
    cout << "Процент нажатий:     " << ad.clickPercent << " %" << endl;
    cout << "Нажатий всего:       " << clicks << endl;
    cout << "Заработок за клик:   " << ad.avgPerClick << " руб." << endl;
    cout << "Доход:               " << income << " руб." << endl;

    return 0;
}
