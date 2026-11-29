// Задача 3. Расчет заработной платы

#include <iostream>
#include <iomanip>
#include <string>
#include <clocale>

using namespace std;

struct Employee
{
    string fullName;  // ФИО работника
    int days;         // отработанные дни
    double dayRate;   // оплата за день
    double bonus;     // премия
};

// Зарплата = отработанные дни * оплата за день + премия
double calculateSalary(const Employee& e)
{
    return e.days * e.dayRate + e.bonus;
}

int main()
{
    setlocale(LC_ALL, ".65001");

    Employee e;

    cout << "Введите ФИО работника: ";
    getline(cin, e.fullName);

    cout << "Введите отработанные дни: ";
    cin >> e.days;

    cout << "Введите оплату за день (руб.): ";
    cin >> e.dayRate;

    cout << "Введите премию (руб.): ";
    cin >> e.bonus;

    if (e.days < 0 || e.dayRate < 0 || e.bonus < 0)
    {
        cout << "Ошибка: значения не могут быть отрицательными." << endl;
        return 1;
    }

    double salary = calculateSalary(e);

    cout << fixed << setprecision(2);
    cout << "\nФИО:              " << e.fullName << endl;
    cout << "Отработано дней:  " << e.days << endl;
    cout << "Оплата за день:   " << e.dayRate << " руб." << endl;
    cout << "Премия:           " << e.bonus << " руб." << endl;
    cout << "Заработная плата: " << salary << " руб." << endl;

    return 0;
}
