#pragma once

template <typename T>
class DynamicArray {
private:
    T* arr;
    int capacity;
    int length;

    void updateSize() {
        int newCapacity = (capacity == 0) ? 1 : capacity * 2;

        T* newArray = new T[newCapacity];

        for (int i = 0; i < length; i++) {
            newArray[i] = arr[i];
        }

        delete[] arr;

        arr = newArray;
        capacity = newCapacity;
    }

public:
    DynamicArray() {
        capacity = 16;
        length = 0;
        arr = new T[capacity];
    }

    DynamicArray(int size) {
        capacity = (size <= 0) ? 16 : size;
        length = 0;
        arr = new T[capacity];
    }

    DynamicArray(const DynamicArray& other) {
        capacity = other.capacity;
        length = other.length;

        arr = new T[capacity];

        for (int i = 0; i < length; i++) {
            arr[i] = other.arr[i];
        }
    }

    DynamicArray& operator=(const DynamicArray& other) {
        if (this == &other) {
            return *this;
        }

        T* newArray = new T[other.capacity];

        for (int i = 0; i < other.length; i++) {
            newArray[i] = other.arr[i];
        }

        delete[] arr;

        arr = newArray;
        capacity = other.capacity;
        length = other.length;

        return *this;
    }

    T& get(int index) {
        return arr[index];
    }

    T& get(int index) const {
        return arr[index];
    }

    int size() const {
        return length;
    }

    int getCapacity() const {
        return capacity;
    }

    int getIndexByVal(const T& val) const {
        for (int i = 0; i < length; i++) {
            if (arr[i] == val) {
                return i;
            }
        }

        return -1;
    }

    void add(int index, const T& val) {
        if (index < 0 || index > length) {
            return;
        }

        if (length >= capacity) {
            updateSize();
        }

        for (int i = length; i > index; i--) {
            arr[i] = arr[i - 1];
        }

        arr[index] = val;
        length++;
    }

    void pushBack(const T& val) {
        add(length, val);
    }

    void remove(int index) {
        if (index < 0 || index >= length) {
            return;
        }

        for (int i = index; i < length - 1; i++) {
            arr[i] = arr[i + 1];
        }

        length--;
    }

    void set(int index, const T& value) {
        if (index < 0 || index >= length) {
            return;
        }

        arr[index] = value;
    }

    ~DynamicArray() {
        delete[] arr;
    }
};