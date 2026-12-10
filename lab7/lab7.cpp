#include <iostream>
#include <string>

template <typename T>
struct Node {
    T data;
    Node* prev;
    Node* next;

    Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
};

template <typename T>
class List {
private:
    Node<T>* head;
    Node<T>* tail;
    int count;

public:
    class Iterator {
    private:
        Node<T>* ptr;
        Node<T>* listTail;

    public:
        Iterator(Node<T>* p = nullptr, Node<T>* t = nullptr) : ptr(p), listTail(t) {}

        T& operator*() {
            return ptr->data;
        }

        const T& operator*() const {
            return ptr->data;
        }

        Iterator& operator++() {
            if (ptr != nullptr) {
                ptr = ptr->next;
            }
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        Iterator& operator--() {
            if (ptr == nullptr) {
                ptr = listTail;
            } else if (ptr->prev != nullptr) {
                ptr = ptr->prev;
            }
            return *this;
        }

        Iterator operator--(int) {
            Iterator temp = *this;
            --(*this);
            return temp;
        }

        bool operator==(const Iterator& other) const {
            return ptr == other.ptr;
        }

        bool operator!=(const Iterator& other) const {
            return ptr != other.ptr;
        }
    };

    List() : head(nullptr), tail(nullptr), count(0) {}

    List(const List& other) : head(nullptr), tail(nullptr), count(0) {
        for (Iterator it = other.begin(); it != other.end(); ++it) {
            pushBack(*it);
        }
    }

    List& operator=(const List& other) {
        if (this == &other) {
            return *this;
        }
        while (!isEmpty()) {
            popFront();
        }
        for (Iterator it = other.begin(); it != other.end(); ++it) {
            pushBack(*it);
        }
        return *this;
    }
    
    ~List() {
        while (!isEmpty()) {
            popFront();
        }
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }

    Iterator begin() const {
        return Iterator(head, tail);
    }

    Iterator end() const {
        return Iterator(nullptr, tail);
    }

    void pushFront(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        count++;
    }

    void pushBack(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (isEmpty()) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }

    void popFront() {
        if (isEmpty()) return;
        Node<T>* temp = head;
        if (head == tail) {
            head = tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }
        delete temp;
        count--;
    }

    void popBack() {
        if (isEmpty()) return;
        Node<T>* temp = tail;
        if (head == tail) {
            head = tail = nullptr;
        } else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        delete temp;
        count--;
    }

    T top() const {
        if (isEmpty()) {
            std::cout << "Список пуст!\n";
            return T{};
        }
        return head->data;
    }

    template <typename Predicate>
    Iterator findIf(Iterator first, Iterator last, Predicate condition) const {
        for (Iterator it = first; it != last; ++it) {
            if (condition(*it)) {
                return it;
            }
        }
        return last;
    }

    template <typename Predicate>
    Iterator findIf(Predicate condition) const {
        return findIf(begin(), end(), condition);
    }

    void print() const {
        if (isEmpty()) {
            std::cout << "Список пуст!\n";
            return;
        }
        for (Iterator it = begin(); it != end(); ++it) {
            std::cout << *it << " ";
        }
        std::cout << "\n";
    }
};

int main() {
    List<int> numbers;
    numbers.pushBack(10);
    numbers.pushBack(20);
    numbers.pushBack(30);
    numbers.pushFront(5);

    std::cout << "Список чисел: ";
    numbers.print();

    List<int>::Iterator it = numbers.begin();
    std::cout << "Первый элемент (*it): " << *it << "\n";

    ++it;
    std::cout << "После ++it: " << *it << "\n";

    it++;
    std::cout << "После it++: " << *it << "\n";

    --it;
    std::cout << "После --it: " << *it << "\n";

    List<int>::Iterator second = numbers.begin();
    ++second;
    if (it == second) {
        std::cout << "it и second указывают на один и тот же элемент\n";
    }
    if (it != numbers.end()) {
        std::cout << "it не находится в конце списка (end())\n";
    }

    List<int>::Iterator foundNum = numbers.findIf(numbers.begin(), numbers.end(), [](int x) { return x > 15; });
    if (foundNum != numbers.end()) {
        std::cout << "Найдено число > 15: " << *foundNum << "\n";
    } else {
        std::cout << "Число > 15 не найдено\n";
    }

    numbers.popFront();
    numbers.popBack();
    std::cout << "После popFront и popBack: ";
    numbers.print();

    List<std::string> words;
    words.pushBack("first");
    words.pushBack("second");
    words.pushFront("zero");

    std::cout << "\nСписок строк: ";
    words.print();

    List<std::string>::Iterator foundWord = words.findIf(
        [](const std::string& s) { return s.length() > 5; }
    );
    if (foundWord != words.end()) {
        std::cout << "Найдено слово длиннее 5 символов: " << *foundWord << "\n";
    }

}