#include <iostream>
#include <cmath>

// Узел двусвязного списка
struct DNode {
    double value;
    DNode* next;
    DNode* prev;

    DNode(double val = 0.0, DNode* nxt = nullptr, DNode* prv = nullptr)
        : value(val), next(nxt), prev(prv) {
    }
};

class DoublyLinkedList {
private:
    DNode* head; // Сторожевой элемент перед началом
    DNode* tail; // Сторожевой элемент после конца
    int element_count;

public:
    DoublyLinkedList() : element_count(0) {
        head = new DNode();
        tail = new DNode();
        head->next = tail;
        tail->prev = head;
    }

    ~DoublyLinkedList() {
        clear();
        delete head;
        delete tail;
    }

    bool empty() const {
        return head->next == tail;
    }

    int size() const {
        return element_count;
    }

    void clear() {
        while (!empty()) {
            pop_front();
        }
    }

    // Указатель на узел по индексу
    DNode* get_node(int index) const {
        if (index < 0 || index >= element_count) return nullptr;
        DNode* curr = head->next;
        for (int i = 0; i < index; ++i) {
            curr = curr->next;
        }
        return curr;
    }

    double& operator[](int index) {
        return get_node(index)->value;
    }

    // Вставка ПЕРЕД заданным узлом
    void insert_before(DNode* elem, double val) {
        if (elem == nullptr || elem == head) return;
        DNode* new_node = new DNode(val, elem, elem->prev);
        elem->prev->next = new_node;
        elem->prev = new_node;
        element_count++;
    }

    // Вставка после заданного узла
    void insert_after(DNode* elem, double val) {
        if (elem == nullptr || elem == tail) return;
        DNode* new_node = new DNode(val, elem->next, elem);
        elem->next->prev = new_node;
        elem->next = new_node;
        element_count++;
    }

    // Удаление конкретного узла по указателю
    void erase(DNode* elem) {
        if (elem == nullptr || elem == head || elem == tail) return;
        elem->prev->next = elem->next;
        elem->next->prev = elem->prev;
        delete elem;
        element_count--;
    }

    // Вставка в начало
    void push_front(double val) {
        insert_after(head, val);
    }

    // Вставка в конец
    void push_back(double val) {
        insert_before(tail, val);
    }

    // Удаление из начала
    void pop_front() {
        if (!empty()) {
            erase(head->next);
        }
    }

    // Удаление из конца
    void pop_back() {
        if (!empty()) {
            erase(tail->prev);
        }
    }

    // Условие сортировки
    bool compare(double a, double b) const {
        return a > b; // По возрастанию
    }

    // Сортировка вставками
    void sort() {
        if (element_count < 2) return;
        for (DNode* i = head->next->next; i != tail; i = i->next) {
            double key = i->value;
            DNode* j = i->prev;
            while (j != head && compare(j->value, key)) {
                j->next->value = j->value;
                j = j->prev;
            }
            j->next->value = key;
        }
    }
    // Вывод
    void print() const {
        std::cout << "head <-> ";
        DNode* curr = head->next;
        while (curr != tail) {
            std::cout << curr->value << " <-> ";
            curr = curr->next;
        }
        std::cout << "tail\n";
    }

    // Вывод в обратном порядке
    void print_reverse() const {
        std::cout << "tail <-> ";
        DNode* curr = tail->prev;
        while (curr != head) {
            std::cout << curr->value << " <-> ";
            curr = curr->prev;
        }
        std::cout << "head\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    DoublyLinkedList list;
    double val;

    std::cout << "Вводите вещественные числа (для окончания ввода введите букву):\n";
    while (std::cin >> val) {
        list.push_back(val);
    }

    std::cin.clear();
    std::cin.ignore(10000, '\n');

    std::cout << "\nИсходный список (" << list.size() << " эл.):\n";
    list.print();

    if (list.size() >= 2) {
        DNode* second = list.get_node(1);
        list.insert_before(second, 11.1);
        list.insert_after(second, 22.2);
        std::cout << "\nПосле insert_before(11.1) и insert_after(22.2) вокруг 2-го элемента:\n";
        list.print();

        list.erase(second);
        std::cout << "\nПосле erase(2-й элемент):\n";
        list.print();
    }

    list.sort();
    std::cout << "\nОтсортированный список:\n";
    list.print();

    std::cout << "Вывод в обратном порядке:\n";
    list.print_reverse();

    return 0;
}
