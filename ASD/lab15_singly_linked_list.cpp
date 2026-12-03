#include <iostream>
#include <cmath>

struct Node {
    double value;
    Node* next;

    Node(double val, Node* nxt = nullptr) : value(val), next(nxt) {}
};

class SinglyLinkedList {
private:
    Node* head;
    Node* tail;
    int element_count;

public:
    SinglyLinkedList() : head(nullptr), tail(nullptr), element_count(0) {}

    ~SinglyLinkedList() {
        while (!empty()) {
            pop_front();
        }
    }

    bool empty() const {
        return head == nullptr;
    }

    int size() const {
        return element_count;
    }

    // Получение указателя на узел по индексу
    Node* get_node(int index) const {
        if (index < 0 || index >= element_count) return nullptr;
        Node* curr = head;
        for (int i = 0; i < index; ++i) {
            curr = curr->next;
        }
        return curr;
    }

    // []
    double& operator[](int index) {
        return get_node(index)->value;
    }

    // Добавление в начало
    void push_front(double val) {
        head = new Node(val, head);
        if (tail == nullptr) {
            tail = head;
        }
        element_count++;
    }

    // Удаление с начала
    void pop_front() {
        if (empty()) return;
        Node* temp = head->next;
        delete head;
        head = temp;
        if (head == nullptr) {
            tail = nullptr;
        }
        element_count--;
    }

    // Вставка после заданного элемента
    void insert_after(Node* elem, double val) {
        if (elem == nullptr) return;
        elem->next = new Node(val, elem->next);
        if (elem == tail) {
            tail = elem->next;
        }
        element_count++;
    }

    // Удаление элемента после заданного
    void erase_after(Node* elem) {
        if (elem == nullptr || elem->next == nullptr) return;
        Node* next_elem = elem->next;
        elem->next = next_elem->next;
        if (next_elem == tail) {
            tail = elem;
        }
        delete next_elem;
        element_count--;
    }

    // Добавление в конец
    void push_back(double val) {
        if (empty()) {
            push_front(val);
        }
        else {
            insert_after(tail, val);
        }
    }


    // Условие сортировки
    bool compare(double a, double b) const {
        return a > b; // По возрастанию
    }

    // Пузырек
    void sort() {
        if (element_count < 2) return;
        bool swapped;
        do {
            swapped = false;
            Node* curr = head;
            while (curr->next != nullptr) {
                if (compare(curr->value, curr->next->value)) {
                    std::swap(curr->value, curr->next->value);
                    swapped = true;
                }
                curr = curr->next;
            }
        } while (swapped);
    }

    void print() const {
        Node* curr = head;
        while (curr != nullptr) {
            std::cout << curr->value << " -> ";
            curr = curr->next;
        }
        std::cout << "nullptr\n";
    }
};

int main() {
    setlocale(LC_ALL, "Russian");
    SinglyLinkedList list;
    double val;

    std::cout << "Вводите вещественные числа (для окончания ввода введите букву):\n";
    while (std::cin >> val) {
        list.push_back(val);
    }

    std::cin.clear();
    std::cin.ignore(10000, '\n');

    std::cout << "\nИсходный список:\n";
    list.print();

    // Демонстрация insert_after и erase_after через get_node (как в видео)
    if (list.size() >= 2) {
        Node* second_node = list.get_node(1); // Указатель на 2-й элемент (индекс 1)
        list.insert_after(second_node, 99.5);
        std::cout << "\nПосле insert_after(get_node(1), 99.5):\n";
        list.print();

        list.erase_after(second_node);
        std::cout << "\nПосле erase_after(get_node(1)) (удалили 99.5):\n";
        list.print();
    }

    list.sort();
    std::cout << "\nОтсортированный список:\n";
    list.print();

    return 0;
}
