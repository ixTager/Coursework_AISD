#pragma once

#include <stdexcept>

class DisjointSet {
private:
    int* parent;
    int* rank;
    int size;

public:
    DisjointSet() : parent(nullptr), rank(nullptr), size(0) {}

    DisjointSet(int count) : parent(nullptr), rank(nullptr), size(0) {
        init(count);
    }

    DisjointSet(const DisjointSet&) = delete;
    DisjointSet& operator=(const DisjointSet&) = delete;

    void init(int count) {
        if (count < 0) {
            throw std::invalid_argument("Invalid set size");
        }

        delete[] parent;
        delete[] rank;

        size = count;

        if (size == 0) {
            parent = nullptr;
            rank = nullptr;
            return;
        }

        parent = new int[size];
        rank = new int[size];

        for (int i = 0; i < size; i++) {
            parent[i] = i;
            rank[i] = 0;
        }
    }

    int getSize() const {
        return size;
    }

    int find(int vertex) {
        if (vertex < 0 || vertex >= size) {
            throw std::out_of_range("Invalid vertex index");
        }

        if (parent[vertex] != vertex) {
            parent[vertex] = find(parent[vertex]);
        }

        return parent[vertex];
    }

    bool Union(int firstVertex, int secondVertex) {
        int rootFirst = find(firstVertex);
        int rootSecond = find(secondVertex);

        if (rootFirst == rootSecond) {
            return false;
        }

        if (rank[rootFirst] < rank[rootSecond]) {
            parent[rootFirst] = rootSecond;
        }
        else if (rank[rootFirst] > rank[rootSecond]) {
            parent[rootSecond] = rootFirst;
        }
        else {
            parent[rootSecond] = rootFirst;
            rank[rootFirst]++;
        }

        return true;
    }

    bool isConnected(int firstVertex, int secondVertex) {
        return find(firstVertex) == find(secondVertex);
    }

    ~DisjointSet() {
        delete[] parent;
        delete[] rank;
    }
};
