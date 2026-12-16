#pragma once

#include "DoublyLinkedList.h"

#include <stdexcept>

template <typename T>
class Queue {
private:
    DoublyLinkedList<T> list;

public:
    Queue() {}

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void push(const T& val) {
        list.add(list.size(), val);
    }

    void pop() {
        if (isEmpty()) {
            return;
        }

        list.remove(0);
    }

    T& front() {
        if (isEmpty()) {
            throw std::out_of_range("Queue is empty");
        }

        return list.getByIndex(0)->data;
    }

    const T& front() const {
        if (isEmpty()) {
            throw std::out_of_range("Queue is empty");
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
