#ifndef LAB8_STRUCTURES_H
#define LAB8_STRUCTURES_H

#include <iostream>
#include <iomanip>
#include <cstring>
#include <clocale>

using namespace std;

// ================== Однонаправленный список ==================

struct SinglyNode
{
    char* info;
    SinglyNode* next;
};

inline char* duplicateString(const char* s)
{
    char* result = new char[strlen(s) + 1];
    strcpy(result, s);
    return result;
}

inline SinglyNode* makeSinglyNode(const char* value)
{
    SinglyNode* node = new SinglyNode;
    node->info = duplicateString(value);
    node->next = nullptr;
    return node;
}

inline void freeSinglyList(SinglyNode* head)
{
    while (head != nullptr)
    {
        SinglyNode* next = head->next;
        delete[] head->info;
        delete head;
        head = next;
    }
}

inline void printSinglyList(SinglyNode* head)
{
    if (head == nullptr)
    {
        cout << "  (список пуст)\n";
        return;
    }
    int index = 1;
    for (SinglyNode* p = head; p != nullptr; p = p->next)
        cout << setw(3) << index++ << ". " << p->info << "\n";
}

inline SinglyNode* appendSingly(SinglyNode* head, SinglyNode*& tail,
                                const char* value)
{
    SinglyNode* node = makeSinglyNode(value);
    if (head == nullptr)
    {
        head = node;
        tail = node;
    }
    else
    {
        tail->next = node;
        tail = node;
    }
    return head;
}

inline SinglyNode* formSinglyList(int n, SinglyNode*& tail)
{
    SinglyNode* head = nullptr;
    tail = nullptr;
    char buffer[256];
    for (int i = 0; i < n; ++i)
    {
        cout << "Элемент " << i + 1 << ": ";
        cin >> buffer;
        head = appendSingly(head, tail, buffer);
    }
    return head;
}

// Добавить элемент с номером position (1..len+1).
// ok = false, если такой номер недопустим.
inline void addSinglyAt(SinglyNode*& head, int position,
                        const char* value, bool& ok)
{
    ok = false;
    if (position < 1)
        return;

    SinglyNode* node = makeSinglyNode(value);
    if (position == 1)
    {
        node->next = head;
        head = node;
        ok = true;
        return;
    }

    SinglyNode* p = head;
    for (int i = 1; i < position - 1 && p != nullptr; ++i)
        p = p->next;

    if (p == nullptr)
    {
        delete[] node->info;
        delete node;
        return;
    }

    node->next = p->next;
    p->next = node;
    ok = true;
}

// ================== Двунаправленный список ==================

struct DoublyNode
{
    double info;
    DoublyNode* next;
    DoublyNode* prev;
};

inline DoublyNode* makeDoublyNode(double value)
{
    DoublyNode* node = new DoublyNode;
    node->info = value;
    node->next = nullptr;
    node->prev = nullptr;
    return node;
}

inline void freeDoublyList(DoublyNode* head)
{
    while (head != nullptr)
    {
        DoublyNode* next = head->next;
        delete head;
        head = next;
    }
}

inline DoublyNode* appendDoubly(DoublyNode* head, DoublyNode*& tail,
                                double value)
{
    DoublyNode* node = makeDoublyNode(value);
    if (head == nullptr)
    {
        head = tail = node;
    }
    else
    {
        node->prev = tail;
        tail->next = node;
        tail = node;
    }
    return head;
}

inline DoublyNode* formDoublyList(int n, DoublyNode*& tail)
{
    DoublyNode* head = nullptr;
    tail = nullptr;
    for (int i = 0; i < n; ++i)
    {
        double value;
        cout << "Элемент " << i + 1 << ": ";
        cin >> value;
        head = appendDoubly(head, tail, value);
    }
    return head;
}

inline void printDoublyForward(DoublyNode* head)
{
    if (head == nullptr)
    {
        cout << "  (список пуст)\n";
        return;
    }
    int index = 1;
    for (DoublyNode* p = head; p != nullptr; p = p->next)
        cout << setw(3) << index++ << ". " << p->info << "\n";
}

inline void printDoublyBackward(DoublyNode* head)
{
    if (head == nullptr)
        return;
    DoublyNode* p = head;
    while (p->next != nullptr)
        p = p->next;
    cout << "  В обратном порядке: ";
    for (; p != nullptr; p = p->prev)
        cout << p->info << " ";
    cout << "\n";
}

// Удалить элементы с чётными номерами (2, 4, 6, ...).
inline void deleteEvenPositions(DoublyNode*& head, int& removed)
{
    removed = 0;
    DoublyNode* cur = head;
    int index = 1;
    while (cur != nullptr)
    {
        DoublyNode* next = cur->next;
        if (index % 2 == 0)
        {
            if (cur->prev != nullptr)
                cur->prev->next = cur->next;
            else
                head = cur->next;
            if (cur->next != nullptr)
                cur->next->prev = cur->prev;
            delete cur;
            ++removed;
        }
        cur = next;
        ++index;
    }
}

// ================== Бинарное дерево ==================

struct TreeNode
{
    char info;
    TreeNode* left;
    TreeNode* right;
};

inline TreeNode* makeTreeNode(char value)
{
    TreeNode* node = new TreeNode;
    node->info = value;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

inline void freeTree(TreeNode* root)
{
    if (root == nullptr)
        return;
    freeTree(root->left);
    freeTree(root->right);
    delete root;
}

// Построение идеально сбалансированного дерева из массива значений.
inline TreeNode* buildBalancedTree(const char* values, int left, int right)
{
    if (left > right)
        return nullptr;
    int mid = (left + right) / 2;
    TreeNode* node = makeTreeNode(values[mid]);
    node->left = buildBalancedTree(values, left, mid - 1);
    node->right = buildBalancedTree(values, mid + 1, right);
    return node;
}

// Печать дерева: корень, затем левое и правое поддеревья с отступами.
inline void printTree(TreeNode* root, int level = 0)
{
    if (root == nullptr)
        return;
    for (int i = 0; i < level; ++i)
        cout << "    ";
    cout << root->info << "\n";
    printTree(root->left, level + 1);
    printTree(root->right, level + 1);
}

// Количество элементов дерева с заданным ключом.
inline int countKey(TreeNode* root, char key)
{
    if (root == nullptr)
        return 0;
    int count = (root->info == key) ? 1 : 0;
    return count + countKey(root->left, key) + countKey(root->right, key);
}

// Вставка в двоичное дерево поиска (равные ключи идут вправо).
inline void insertBST(TreeNode*& root, char key)
{
    if (root == nullptr)
    {
        root = makeTreeNode(key);
        return;
    }
    if (key < root->info)
        insertBST(root->left, key);
    else
        insertBST(root->right, key);
}

inline void insertAllToBST(TreeNode* root, TreeNode*& bst)
{
    if (root == nullptr)
        return;
    insertAllToBST(root->left, bst);
    insertBST(bst, root->info);
    insertAllToBST(root->right, bst);
}

// Преобразовать идеально сбалансированное дерево в дерево поиска.
inline TreeNode* convertToBST(TreeNode* root)
{
    TreeNode* bst = nullptr;
    insertAllToBST(root, bst);
    freeTree(root);
    return bst;
}

// ================== Подменю ==================

inline void singlyMenu()
{
    SinglyNode* head = nullptr;
    SinglyNode* tail = nullptr;
    int choice;
    do
    {
        cout << "\n--- Однонаправленный список (поле char*) ---\n";
        cout << "1. Сформировать список\n";
        cout << "2. Напечатать список\n";
        cout << "3. Добавить элемент с заданным номером\n";
        cout << "4. Удалить список из памяти\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int n;
            cout << "Количество элементов: ";
            cin >> n;
            freeSinglyList(head);
            head = nullptr;
            tail = nullptr;
            if (n > 0)
                head = formSinglyList(n, tail);
            else
                cout << "Список пуст.\n";
            break;
        }
        case 2:
            printSinglyList(head);
            break;
        case 3:
        {
            int position;
            char value[256];
            cout << "Введите номер (с 1) и значение: ";
            cin >> position >> value;
            bool ok = false;
            addSinglyAt(head, position, value, ok);
            if (!ok)
                cout << "Элемент с заданным номером не найден: добавление невозможно.\n";
            else
            {
                tail = head;
                while (tail != nullptr && tail->next != nullptr)
                    tail = tail->next;
                cout << "Элемент добавлен.\n";
            }
            break;
        }
        case 4:
            freeSinglyList(head);
            head = nullptr;
            tail = nullptr;
            cout << "Список удалён из памяти.\n";
            break;
        case 0:
            freeSinglyList(head);
            break;
        default:
            cout << "Неверный пункт меню.\n";
        }
    } while (choice != 0);
}

inline void doublyMenu()
{
    DoublyNode* head = nullptr;
    DoublyNode* tail = nullptr;
    int choice;
    do
    {
        cout << "\n--- Двунаправленный список (поле double) ---\n";
        cout << "1. Сформировать список\n";
        cout << "2. Напечатать список\n";
        cout << "3. Удалить элементы с чётными номерами\n";
        cout << "4. Удалить список из памяти\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int n;
            cout << "Количество элементов: ";
            cin >> n;
            freeDoublyList(head);
            head = nullptr;
            tail = nullptr;
            if (n > 0)
                head = formDoublyList(n, tail);
            else
                cout << "Список пуст.\n";
            break;
        }
        case 2:
            printDoublyForward(head);
            printDoublyBackward(head);
            break;
        case 3:
        {
            if (head == nullptr)
            {
                cout << "Ошибка: список пуст, удалять элементы нельзя.\n";
                break;
            }
            int removed = 0;
            deleteEvenPositions(head, removed);
            tail = head;
            while (tail != nullptr && tail->next != nullptr)
                tail = tail->next;
            if (removed == 0)
                cout << "Элементов с чётными номерами не найдено.\n";
            else
                cout << "Удалено элементов: " << removed << "\n";
            break;
        }
        case 4:
            freeDoublyList(head);
            head = nullptr;
            tail = nullptr;
            cout << "Список удалён из памяти.\n";
            break;
        case 0:
            freeDoublyList(head);
            break;
        default:
            cout << "Неверный пункт меню.\n";
        }
    } while (choice != 0);
}

inline void treeMenu()
{
    TreeNode* tree = nullptr;
    int choice;
    do
    {
        cout << "\n--- Бинарное дерево (поле char) ---\n";
        cout << "1. Сформировать идеально сбалансированное дерево\n";
        cout << "2. Напечатать дерево\n";
        cout << "3. Найти количество элементов с заданным ключом\n";
        cout << "4. Преобразовать в дерево поиска\n";
        cout << "5. Удалить дерево из памяти\n";
        cout << "0. Назад\n";
        cout << "Выбор: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            int n;
            cout << "Количество элементов: ";
            cin >> n;
            if (n <= 0)
            {
                cout << "Ошибка: количество должно быть положительным.\n";
                break;
            }
            char* values = new char[n];
            cout << "Введите " << n << " символов: ";
            for (int i = 0; i < n; ++i)
                cin >> values[i];
            freeTree(tree);
            tree = buildBalancedTree(values, 0, n - 1);
            delete[] values;
            cout << "Дерево сформировано.\n";
            break;
        }
        case 2:
            if (tree == nullptr)
                cout << "  (дерево пусто)\n";
            else
                printTree(tree);
            break;
        case 3:
        {
            if (tree == nullptr)
            {
                cout << "Ошибка: дерево не сформировано.\n";
                break;
            }
            char key;
            cout << "Введите ключ: ";
            cin >> key;
            int count = countKey(tree, key);
            if (count == 0)
                cout << "Элементы с заданным ключом не найдены.\n";
            else
                cout << "Количество элементов с ключом '" << key << "': "
                     << count << "\n";
            break;
        }
        case 4:
            if (tree == nullptr)
            {
                cout << "Ошибка: дерево не сформировано.\n";
                break;
            }
            tree = convertToBST(tree);
            cout << "Дерево преобразовано в дерево поиска.\n";
            break;
        case 5:
            freeTree(tree);
            tree = nullptr;
            cout << "Дерево удалено из памяти.\n";
            break;
        case 0:
            freeTree(tree);
            break;
        default:
            cout << "Неверный пункт меню.\n";
        }
    } while (choice != 0);
}

#endif
