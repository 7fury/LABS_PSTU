#include "lab8_structures.h"

int main()
{
    setlocale(LC_ALL, ".65001");

    int choice;
    do
    {
        cout << "\n========== Лабораторная работа №8 ==========\n";
        cout << "1. Однонаправленный список\n";
        cout << "2. Двунаправленный список\n";
        cout << "3. Бинарное дерево\n";
        cout << "0. Выход\n";
        cout << "Выберите динамическую структуру: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            singlyMenu();
            break;
        case 2:
            doublyMenu();
            break;
        case 3:
            treeMenu();
            break;
        case 0:
            cout << "Завершение работы.\n";
            break;
        default:
            cout << "Неверный пункт меню.\n";
        }
    } while (choice != 0);

    return 0;
}
