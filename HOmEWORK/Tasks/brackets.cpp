// Проверка правильности расстановки скобок (), [] и {} с помощью стека.
#include <iostream>
#include <string>
#include <clocale>

using namespace std;

const int MAX_SIZE = 256;

bool isOpening(char c)
{
    return c == '(' || c == '[' || c == '{';
}

bool isMatching(char open, char close)
{
    return (open == '(' && close == ')') ||
           (open == '[' && close == ']') ||
           (open == '{' && close == '}');
}

bool checkBrackets(const string& s)
{
    char stack[MAX_SIZE];
    int top = -1;
    bool hasBrackets = false;

    for (char c : s)
    {
        if (isOpening(c))
        {
            if (top >= MAX_SIZE - 1)
                return false;

            stack[++top] = c;
            hasBrackets = true;
        }
        else if (c == ')' || c == ']' || c == '}')
        {
            hasBrackets = true;

            if (top < 0 || !isMatching(stack[top], c))
                return false;

            --top;
        }
    }

    return hasBrackets && top == -1;
}

int main()
{
    setlocale(LC_ALL, ".65001");

    string s;
    cout << "Введите строку со скобками: ";
    getline(cin, s);

    if (checkBrackets(s))
        cout << "Скобки расположены верно." << endl;
    else
        cout << "Скобки расположены неверно." << endl;

    return 0;
}
