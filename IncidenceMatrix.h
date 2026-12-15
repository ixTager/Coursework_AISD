#pragma once

#include "DynamicArray.h"
#include <stdexcept>

class IncidenceMatrix {
private:
    int countVertex;
    int countEdges;

    DynamicArray<DynamicArray<int>> values;

public:
    IncidenceMatrix() : countVertex(0), countEdges(0) {}

    IncidenceMatrix(int vertexCount)
        : countVertex(0), countEdges(0) {
        init(vertexCount);
    }

    IncidenceMatrix(const IncidenceMatrix&) = delete;
    IncidenceMatrix& operator=(const IncidenceMatrix&) = delete;

    void init(int vertexCount) {
        if (vertexCount < 0) {
            throw std::invalid_argument("Invalid vertex count");
        }

        values = DynamicArray<DynamicArray<int>>();

        countVertex = vertexCount;
        countEdges = 0;

        for (int i = 0; i < countVertex; i++) {
            DynamicArray<int> row;
            values.pushBack(row);
        }
    }

    int addEdge(int firstVertex, int secondVertex) {
        if (firstVertex < 0 || firstVertex >= countVertex ||
            secondVertex < 0 || secondVertex >= countVertex ||
            firstVertex == secondVertex) {
            throw std::out_of_range("Invalid vertex index");
        }

        for (int i = 0; i < countVertex; i++) {
            values.get(i).pushBack(0);
        }

        values.get(firstVertex).set(countEdges, 1);
        values.get(secondVertex).set(countEdges, 1);

        return countEdges++;
    }

    int getValue(int vertexIndex, int edgeIndex) {
        if (vertexIndex < 0 || vertexIndex >= countVertex ||
            edgeIndex < 0 || edgeIndex >= countEdges) {
            throw std::out_of_range("Invalid matrix index");
        }

        return values.get(vertexIndex).get(edgeIndex);
    }

    void setIncident(int vertexIndex, int edgeIndex, int value) {
        if (vertexIndex < 0 || vertexIndex >= countVertex ||
            edgeIndex < 0 || edgeIndex >= countEdges) {
            throw std::out_of_range("Invalid matrix index");
        }

        if (value != 0 && value != 1) {
            throw std::invalid_argument("Invalid incidence value");
        }

        values.get(vertexIndex).set(edgeIndex, value);
    }

    int getVertexCount() {
        return countVertex;
    }

    int getEdgeCount() {
        return countEdges;
    }
};
