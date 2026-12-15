#pragma once

template <typename T>
class DoublyLinkedList {
public:
    struct Node {
        T data;
        Node* prev;
        Node* next;

        Node(const T& val)
            : data(val), prev(nullptr), next(nullptr) {
        }
    };

private:
    Node* head;
    Node* tail;
    int length;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr), length(0) {}

    DoublyLinkedList(const T& val) : head(nullptr), tail(nullptr), length(0) {
        add(0, val);
    }

    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    Node* getByIndex(int index) const {
        if (index < 0 || index >= length) {
            return nullptr;
        }

        Node* current;

        if (index < length / 2) {
            current = head;

            for (int i = 0; i < index; i++) {
                current = current->next;
            }
        }
        else {
            current = tail;

            for (int i = length - 1; i > index; i--) {
                current = current->prev;
            }
        }

        return current;
    }

    Node* getByVal(const T& data) const {
        Node* current = head;

        while (current != nullptr) {
            if (current->data == data) {
                return current;
            }

            current = current->next;
        }

        return nullptr;
    }

    void add(int index, const T& data) {
        if (index < 0 || index > length) {
            return;
        }

        Node* newNode = new Node(data);

        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else if (index == 0) {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        else if (index == length) {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        else {
            Node* current = getByIndex(index);

            newNode->next = current;
            newNode->prev = current->prev;

            current->prev->next = newNode;
            current->prev = newNode;
        }

        length++;
    }

    void remove(int index) {
        Node* toDelete = getByIndex(index);

        if (toDelete == nullptr) {
            return;
        }

        if (toDelete->prev != nullptr) {
            toDelete->prev->next = toDelete->next;
        }
        else {
            head = toDelete->next;
        }

        if (toDelete->next != nullptr) {
            toDelete->next->prev = toDelete->prev;
        }
        else {
            tail = toDelete->prev;
        }

        delete toDelete;
        length--;
    }

    int size() const {
        return length;
    }

    bool isEmpty() const {
        return length == 0;
    }

    ~DoublyLinkedList() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }

        tail = nullptr;
        length = 0;
    }
};
