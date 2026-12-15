#pragma once

#include <iostream>
#include "DoublyLinkedList.h"

template <typename T>
class Queue {
private:
	DoublyLinkedList<T> list;
	int capacity;

public:
	Queue() : capacity(0) {}

	void push(T* val) {
		if (capacity > 0) list.add(capacity - 1, val);
		else list.add(0, val);
		capacity++;
	}

	void pop() {
		if (isEmpty()) return;

		list.remove(0);
		capacity--;
	}

	T* getFirstElement() {
		if (isEmpty()) return nullptr;

		auto top = list.getByIndex(0);
		return top->data;
	}

	bool isEmpty() {
		return capacity == 0;
	}

	int size() { return capacity; }

	~Queue() {
		while (!isEmpty()) {
			delete getFirstElement();
			pop();
		}
	}

};