#include <iostream>
#include <cstring>
#include <clocale>
#include <vector>

using namespace std;

// Лабораторная работа № 11.2. Стек (обычный, односвязный).
// Вариант 22: информационное поле типа char* (строка символов).
// 8 общих операций:
//   1) добавить элемент в начало (вершину); 2) в конец (дно);
//   3) по индексу; 4) перед заданным элементом; 5) после заданного элемента;
//   6) удалить k элементов с заданного индекса; 7) добавить k элементов с индекса;
//   8) отсортировать методом вставки с пошаговым выводом.
// Дополнительно для варианта 22: удалить элемент с заданным ключом и
// добавить k элементов перед элементом с заданным ключом.
// Индексация элементов стека — с нуля от вершины.

// ==================== Вспомогательные функции ====================

char* copyString(const char* s)
{
    int len = static_cast<int>(strlen(s));
    char* p = new char[len + 1];
    strcpy(p, s);
    return p;
}

struct Node
{
    char* key;
    Node* next;
};

Node* makeNode(const char* value)
{
    Node* p = new Node;
    p->key = copyString(value);
    p->next = NULL;
    return p;
}

void pushNode(Node*& top, Node* node)
{
    if (node == NULL)
        return;
    node->next = top;
    top = node;
}

Node* popNode(Node*& top)
{
    if (top == NULL)
        return NULL;
    Node* node = top;
    top = top->next;
    node->next = NULL;
    return node;
}

int stackLength(Node* top)
{
    int length = 0;
    while (top != NULL)
    {
        length++;
        top = top->next;
    }
    return length;
}

void printStack(Node* top, const char* title)
{
    cout << title << " (от вершины): ";
    if (top == NULL)
    {
        cout << "(стек пуст)\n";
        return;
    }
    Node* p = top;
    while (p != NULL)
    {
        cout << p->key;
        if (p->next != NULL)
            cout << " -> ";
        p = p->next;
    }
    cout << "\n";
}

Node* findNode(Node* top, const char* target)
{
    while (top != NULL && strcmp(top->key, target) != 0)
        top = top->next;
    return top;
}

void clearStack(Node*& top)
{
    while (top != NULL)
    {
        Node* temp = popNode(top);
        delete[] temp->key;
        delete temp;
    }
}

// ==================== Операции со стеком ====================

// 1. Добавление элемента в начало (вершину) стека
void pushFront(Node*& top, const char* value)
{
    pushNode(top, makeNode(value));
}

// 2. Добавление элемента в конец (дно) стека
void pushBack(Node*& top, const char* value)
{
    Node* node = makeNode(value);
    if (top == NULL)
    {
        top = node;
        return;
    }
    Node* cur = top;
    while (cur->next != NULL)
        cur = cur->next;
    cur->next = node;
}

// 3. Добавление элемента по индексу (0 — вершина, длина — дно)
void insertAt(Node*& top, int index, const char* value)
{
    if (index < 0)
    {
        cout << "Индекс не может быть отрицательным.\n";
        return;
    }

    int length = stackLength(top);
    if (index > length)
    {
        cout << "Индекс " << index << " больше длины стека ("
             << length << "), элемент добавлен на дно.\n";
        index = length;
    }

    Node* temp = NULL;
    for (int i = 0; i < index && top != NULL; i++)
        pushNode(temp, popNode(top));

    pushFront(top, value);

    while (temp != NULL)
        pushNode(top, popNode(temp));
}

// 4. Добавление элемента перед заданным элементом
void insertBefore(Node*& top, const char* target, const char* value)
{
    Node* temp = NULL;
    while (top != NULL && strcmp(top->key, target) != 0)
        pushNode(temp, popNode(top));

    if (top == NULL)
    {
        cout << "Элемент \"" << target << "\" не найден.\n";
        while (temp != NULL)
            pushNode(top, popNode(temp));
        return;
    }

    pushFront(top, value);

    while (temp != NULL)
        pushNode(top, popNode(temp));
}

// 5. Добавление элемента после заданного элемента
void insertAfter(Node*& top, const char* target, const char* value)
{
    Node* temp = NULL;
    while (top != NULL && strcmp(top->key, target) != 0)
        pushNode(temp, popNode(top));

    if (top == NULL)
    {
        cout << "Элемент \"" << target << "\" не найден.\n";
        while (temp != NULL)
            pushNode(top, popNode(temp));
        return;
    }

    pushNode(temp, popNode(top));
    pushFront(top, value);

    while (temp != NULL)
        pushNode(top, popNode(temp));
}

// 6. Удаление k элементов, начиная с заданного индекса
void eraseK(Node*& top, int index, int k)
{
    if (top == NULL || k <= 0 || index < 0)
    {
        cout << "Недопустимые параметры удаления.\n";
        return;
    }

    int length = stackLength(top);
    if (index >= length)
    {
        cout << "Индекс " << index << " выходит за пределы стека (длина "
             << length << ").\n";
        return;
    }
    if (index + k > length)
        k = length - index;

    Node* temp = NULL;
    for (int i = 0; i < index && top != NULL; i++)
        pushNode(temp, popNode(top));

    for (int i = 0; i < k && top != NULL; i++)
    {
        Node* removed = popNode(top);
        delete[] removed->key;
        delete removed;
    }

    while (temp != NULL)
        pushNode(top, popNode(temp));
}

// 7. Добавление k элементов, начиная с заданного индекса
void insertK(Node*& top, int index, int k, const char values[][128])
{
    if (k <= 0 || index < 0)
    {
        cout << "Недопустимые параметры добавления.\n";
        return;
    }
    for (int i = 0; i < k; i++)
        insertAt(top, index + i, values[i]);
}

// 8. Сортировка стека методом вставки (вывод хода сортировки)
void insertionSort(Node*& top)
{
    cout << "Ход сортировки вставками (стек, от вершины к дну):\n";

    vector<Node*> nodes;
    Node* cur = top;
    while (cur != NULL)
    {
        Node* nextNode = cur->next;
        cur->next = NULL;
        nodes.push_back(cur);
        cur = nextNode;
    }
    top = NULL;

    if (nodes.empty())
    {
        cout << "  Стек пуст — сортировка не требуется.\n";
        return;
    }

    cout << "  Шаг 1: вставлен элемент \"" << nodes[0]->key
         << "\" | отсортированная часть: " << nodes[0]->key << "\n";

    for (int i = 1; i < static_cast<int>(nodes.size()); i++)
    {
        Node* keyNode = nodes[i];
        int j = i - 1;
        while (j >= 0 && strcmp(nodes[j]->key, keyNode->key) > 0)
        {
            nodes[j + 1] = nodes[j];
            j--;
        }
        nodes[j + 1] = keyNode;

        cout << "  Шаг " << (i + 1) << ": вставлен элемент \""
             << keyNode->key << "\" | отсортированная часть: ";
        for (int k = 0; k <= i; k++)
        {
            cout << nodes[k]->key;
            if (k < i)
                cout << " -> ";
        }
        cout << "\n";
    }

    // Восстанавливаем стек: вершина должна содержать минимальный элемент.
    for (int i = static_cast<int>(nodes.size()) - 1; i >= 0; i--)
        pushNode(top, nodes[i]);
}

// Удаление первого элемента с заданным ключом (вариант 22)
void deleteByKey(Node*& top, const char* target)
{
    if (top == NULL)
    {
        cout << "Стек пуст.\n";
        return;
    }

    if (strcmp(top->key, target) == 0)
    {
        Node* removed = popNode(top);
        delete[] removed->key;
        delete removed;
        cout << "Элемент \"" << target << "\" удалён.\n";
        return;
    }

    Node* temp = NULL;
    while (top != NULL && strcmp(top->key, target) != 0)
        pushNode(temp, popNode(top));

    if (top == NULL)
    {
        cout << "Элемент \"" << target << "\" не найден.\n";
    }
    else
    {
        Node* removed = popNode(top);
        delete[] removed->key;
        delete removed;
        cout << "Элемент \"" << target << "\" удалён.\n";
    }

    while (temp != NULL)
        pushNode(top, popNode(temp));
}

// Добавление k элементов перед элементом с заданным ключом (вариант 22)
void insertKBeforeKey(Node*& top, const char* target, int k,
                      const char values[][128])
{
    if (findNode(top, target) == NULL)
    {
        cout << "Элемент \"" << target << "\" не найден.\n";
        return;
    }
    if (k <= 0)
    {
        cout << "Количество элементов должно быть положительным.\n";
        return;
    }
    for (int i = 0; i < k; i++)
        insertBefore(top, target, values[i]);
}

// ==================== Меню стека ====================

void runStack()
{
    Node* top = NULL;
    int choice;

    do
    {
        cout << "\n--- Стек (вариант 22) ---\n";
        cout << " 1. Добавить элемент в начало (вершину)\n";
        cout << " 2. Добавить элемент в конец (дно)\n";
        cout << " 3. Добавить элемент по индексу\n";
        cout << " 4. Добавить перед заданным элементом\n";
        cout << " 5. Добавить после заданного элемента\n";
        cout << " 6. Удалить k элементов с заданного индекса\n";
        cout << " 7. Добавить k элементов с заданного индекса\n";
        cout << " 8. Отсортировать методом вставки (пошагово)\n";
        cout << " 9. Удалить элемент с заданным ключом (вариант 22)\n";
        cout << "10. Добавить k элементов перед заданным ключом (вариант 22)\n";
        cout << "11. Показать стек\n";
        cout << " 0. Назад\n";
        cout << "Выбор: ";
        cin >> choice;

        if (!cin)
        {
            cin.clear();
            cin.ignore(1024, '\n');
            cout << "Некорректный ввод.\n";
            continue;
        }

        char value[128];
        char target[128];
        int index, k;

        switch (choice)
        {
        case 1:
            cout << "Введите значение: ";
            cin >> value;
            pushFront(top, value);
            printStack(top, "Стек");
            break;
        case 2:
            cout << "Введите значение: ";
            cin >> value;
            pushBack(top, value);
            printStack(top, "Стек");
            break;
        case 3:
            cout << "Введите индекс и значение: ";
            cin >> index >> value;
            insertAt(top, index, value);
            printStack(top, "Стек");
            break;
        case 4:
            cout << "Введите заданный элемент и новое значение: ";
            cin >> target >> value;
            insertBefore(top, target, value);
            printStack(top, "Стек");
            break;
        case 5:
            cout << "Введите заданный элемент и новое значение: ";
            cin >> target >> value;
            insertAfter(top, target, value);
            printStack(top, "Стек");
            break;
        case 6:
            cout << "Введите индекс и количество k: ";
            cin >> index >> k;
            eraseK(top, index, k);
            printStack(top, "Стек");
            break;
        case 7:
            cout << "Введите индекс и количество k: ";
            cin >> index >> k;
            if (k > 0 && k <= 100)
            {
                char values[128][128];
                for (int i = 0; i < k; i++)
                {
                    cout << "Введите значение нового элемента " << (i + 1) << ": ";
                    cin >> values[i];
                }
                insertK(top, index, k, values);
            }
            else
                cout << "Недопустимое количество элементов.\n";
            printStack(top, "Стек");
            break;
        case 8:
            insertionSort(top);
            printStack(top, "Отсортированный стек");
            break;
        case 9:
            cout << "Введите ключ для удаления: ";
            cin >> target;
            deleteByKey(top, target);
            printStack(top, "Стек");
            break;
        case 10:
            cout << "Введите заданный ключ и количество k: ";
            cin >> target >> k;
            if (k > 0 && k <= 100)
            {
                char values[128][128];
                for (int i = 0; i < k; i++)
                {
                    cout << "Введите значение нового элемента " << (i + 1) << ": ";
                    cin >> values[i];
                }
                insertKBeforeKey(top, target, k, values);
            }
            else
                cout << "Недопустимое количество элементов.\n";
            printStack(top, "Стек");
            break;
        case 11:
            printStack(top, "Стек");
            break;
        case 0:
            break;
        default:
            cout << "Нет такого пункта меню.\n";
            break;
        }
    } while (choice != 0);

    clearStack(top);
}

int main()
{
    setlocale(LC_ALL, ".65001");

    cout << "========== Лабораторная работа № 11.2. Стек (вариант 22) ==========\n";
    runStack();
    cout << "Завершение работы.\n";
    return 0;
}
