#include <iostream>
#include <cmath>

// Узел односвязного циклического списка
struct SCNode {
    double value;
    SCNode* next;

    SCNode(double val = 0.0, SCNode* nxt = nullptr)
        : value(val), next(nxt) {
    }
};

class CircularSinglyLinkedList {
private:
    SCNode* sentinel; // Сторожевой узел, замыкающий кольцо
    SCNode* tail;
    int element_count;

public:
    CircularSinglyLinkedList() : element_count(0) {
        sentinel = new SCNode();
        sentinel->next = sentinel;
        tail = sentinel;
    }

    ~CircularSinglyLinkedList() {
        clear();
        delete sentinel;
    }

    bool empty() const {
        return sentinel->next == sentinel;
    }

    int size() const {
        return element_count;
    }

    void clear() {
        while (!empty()) {
            pop_front();
        }
    }

    // Получение указателя на узел по индексу
    SCNode* get_node(int index) const {
        if (empty() || index < 0) return nullptr;
        index %= element_count;
        SCNode* curr = sentinel->next;
        for (int i = 0; i < index; ++i) {
            curr = curr->next;
        }
        return curr;
    }

    //[]
    double& operator[](int index) {
        return get_node(index)->value;
    }

    // Вставка после заданного узла
    void insert_after(SCNode* elem, double val) {
        if (elem == nullptr) return;
        elem->next = new SCNode(val, elem->next);
        // Если вставляли после хвоста
        if (elem == tail) {
            tail = elem->next;
        }
        element_count++;
    }

    // Удаление узла после заданного
    void erase_after(SCNode* elem) {
        if (elem == nullptr || elem->next == sentinel) return;
        SCNode* to_delete = elem->next;
        elem->next = to_delete->next;
        // Если удалили последний элемент
        if (to_delete == tail) {
            tail = elem;
        }
        delete to_delete;
        element_count--;
    }

    // Добавление в начало
    void push_front(double val) {
        insert_after(sentinel, val);
    }

    // Добавление в конец
    void push_back(double val) {
        insert_after(tail, val);
    }

    // Удаление первого элемента
    void pop_front() {
        if (!empty()) {
            erase_after(sentinel);
        }
    }

    // Условие сортировки
    bool compare(double a, double b) const {
        return a > b; // По возрастанию
    }

    // Пузырек по кольцу
    void sort() {
        if (element_count < 2) return;
        bool swapped;
        do {
            swapped = false;
            SCNode* curr = sentinel->next;
            while (curr->next != sentinel) {
                if (compare(curr->value, curr->next->value)) {
                    std::swap(curr->value, curr->next->value);
                    swapped = true;
                }
                curr = curr->next;
            }
        } while (swapped);
    }

    // Вывод списка по кругу
    void print() const {
        std::cout << "[head] -> ";
        SCNode* curr = sentinel->next;
        while (curr != sentinel) {
            std::cout << curr->value << " -> ";
            curr = curr->next;
        }
        std::cout << "[head (замкнуто)]\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    CircularSinglyLinkedList list;
    double val;

    std::cout << "Вводите вещественные числа (для окончания ввода введите букву):\n";
    while (std::cin >> val) {
        list.push_back(val);
    }

    std::cin.clear();
    std::cin.ignore(10000, '\n');

    std::cout << "\nИсходный односвязный циклический список (" << list.size() << " эл.):\n";
    list.print();

    if (list.size() >= 2) {
        SCNode* second = list.get_node(1);
        list.insert_after(second, 55.5);
        std::cout << "\nПосле insert_after(get_node(1), 55.5):\n";
        list.print();

        list.erase_after(second);
        std::cout << "\nПосле erase_after(get_node(1)) (удалили 55.5):\n";
        list.print();
    }

    list.sort();
    std::cout << "\nОтсортированный список:\n";
    list.print();


    return 0;
}
