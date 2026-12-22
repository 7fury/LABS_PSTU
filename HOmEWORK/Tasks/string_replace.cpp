// Замена символа в слове и вывод слова справа налево:
// если длина слова больше 5, заменяется первая буква,
// иначе — последняя.
#include <iostream>
#include <string>
#include <clocale>

using namespace std;

int main()
{
    setlocale(LC_ALL, ".65001");

    string word;
    cout << "Введите слово: ";
    cin >> word;

    if (word.empty())
    {
        cout << "Ошибка: слово не должно быть пустым." << endl;
        return 1;
    }

    if (word.length() > 5)
        word[0] = 'X';
    else
        word[word.length() - 1] = 'X';

    cout << "Результат: ";
    for (int i = static_cast<int>(word.length()) - 1; i >= 0; --i)
        cout << word[i];

    cout << endl;
    return 0;
}
