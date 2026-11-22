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
    Node<T>* current;
    int count;

public:
    List() : head(nullptr), tail(nullptr), current(nullptr), count(0) {}

    ~List() {
        while (head != nullptr) {
            popFront();
        }
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }


    void pushFront(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (isEmpty()) {
            head = tail = current = newNode;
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
            head = tail = current = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        count++;
    }


    void popFront() {
        if (isEmpty()) {
            return;
        }

        Node<T>* temp = head;
        if (head == tail) {
            head = tail = current = nullptr;
        } else {
            if (current == head) {
                current = head->next;
            }
            head = head->next;
            head->prev = nullptr;
        }
        delete temp;
        count--;
    }


    void popBack() {
        if (isEmpty()) {
            return;
        }

        Node<T>* temp = tail;
        if (head == tail) {
            head = tail = current = nullptr;
        } else {
            if (current == tail) {
                current = tail->prev;
            }
            tail = tail->prev;
            tail->next = nullptr;
        }
        delete temp;
        count--;
    }


    T peek() const {
        if (current == nullptr) {
            std::cout << "List is empty!\n";
            return T{};
        }
        return current->data;
    }


    T top() const {
        if (head == nullptr) {
            std::cout << "List is empty!\n";
            return T{};
        }
        return head->data;
    }


    void resetCurrent() {
        current = head;
    }


    void print() const {
        if (isEmpty()) {
            std::cout << "List is empty!\n";
            return;
        }

        Node<T>* temp = head;
        while (temp != nullptr) {
            if (temp == current) {
                std::cout << "[" << temp->data << "] ";
            } else {
                std::cout << temp->data << " ";
            }
            temp = temp->next;
        }
        std::cout << "\n";
    }


    List& operator++() {
        if (current != nullptr && current->next != nullptr) {
            current = current->next;
        }
        return *this;
    }


    void operator++(int) {
        ++(*this);
    }


    List& operator--() {
        if (current != nullptr && current->prev != nullptr) {
            current = current->prev;
        }
        return *this;
    }


    void operator--(int) {
        --(*this);
    }
};

int main() {
    List<int> numbers;

    numbers.pushBack(10);
    numbers.pushBack(20);
    numbers.pushBack(30);
    numbers.pushFront(5);

    std::cout << "Numbers list: ";
    numbers.print();
    std::cout << "top(): " << numbers.top() << "\n";
    std::cout << "peek(): " << numbers.peek() << "\n\n";

    ++numbers;
    std::cout << "After ++: ";
    numbers.print();
    std::cout << "peek(): " << numbers.peek() << "\n\n";

    numbers--;
    std::cout << "After --: ";
    numbers.print();

    numbers.popFront();
    numbers.popBack();
    std::cout << "After popFront and popBack: ";
    numbers.print();


    List<std::string> words;
    words.pushBack("first");
    words.pushBack("second");
    words.pushFront("zero");

    std::cout << "\nStrings list: ";
    words.print();

}