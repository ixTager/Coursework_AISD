#pragma once

#include "DoublyLinkedList.h"
#include <stdexcept>

template <typename T>
class Stack {
private:
    DoublyLinkedList<T> list;

public:
    Stack() {}

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T& val) {
        list.add(0, val);
    }

    void pop() {
        if (isEmpty()) {
            return;
        }

        list.remove(0);
    }

    T& top() {
        if (isEmpty()) {
            throw std::out_of_range("Stack is empty");
        }

        return list.getByIndex(0)->data;
    }

    const T& top() const {
        if (isEmpty()) {
            throw std::out_of_range("Stack is empty");
        }

        return list.getByIndex(0)->data;
    }

    bool isEmpty() const {
        return list.isEmpty();
    }

    int size() const {
        return list.size();
    }
};
