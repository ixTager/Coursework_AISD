#pragma once

#include "DynamicArray.h"
#include <stdexcept>

class AdjacencyMatrix {
private:
    int countVertex;
    DynamicArray<DynamicArray<int>> arrayWeight;

public:
    AdjacencyMatrix() : countVertex(0) {}

    AdjacencyMatrix(int count) : countVertex(0) {
        init(count);
    }

    void init(int count) {
        if (count < 0) {
            throw std::invalid_argument("Invalid vertex count");
        }

        arrayWeight = DynamicArray<DynamicArray<int>>();
        countVertex = 0;

        for (int i = 0; i < count; i++) {
            DynamicArray<int> row;

            for (int j = 0; j < count; j++) {
                row.pushBack(0);
            }

            arrayWeight.pushBack(row);
            countVertex++;
        }
    }

    int getWeight(int firstIndex, int secondIndex) const {
        if (firstIndex < 0 || firstIndex >= countVertex ||
            secondIndex < 0 || secondIndex >= countVertex) {
            throw std::out_of_range("Invalid vertex index");
        }

        return arrayWeight.get(firstIndex).get(secondIndex);
    }

    void setWeight(int firstIndex, int secondIndex, int weight) {
        if (firstIndex < 0 || firstIndex >= countVertex ||
            secondIndex < 0 || secondIndex >= countVertex) {
            throw std::out_of_range("Invalid vertex index");
        }

        if (weight < 0 || weight > 1023) {
            throw std::invalid_argument("Invalid edge weight");
        }

        arrayWeight.get(firstIndex).set(secondIndex, weight);
        arrayWeight.get(secondIndex).set(firstIndex, weight);
    }

    bool hasEdge(int firstIndex, int secondIndex) const {
        return getWeight(firstIndex, secondIndex) != 0;
    }

    int getVertexCount() {
        return countVertex;
    }
};
