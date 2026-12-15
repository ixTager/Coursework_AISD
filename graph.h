
#pragma once

#include "DynamicArray.h"
#include "Nodes.h"
#include "AdjacencyMatrix.h"
#include "AdjacencyList.h"
#include "IncidenceMatrix.h"

#include <stdexcept>

class Graph {
private:
    DynamicArray<Vertex> vertices;
    DynamicArray<Edge> edges;

    AdjacencyMatrix adjacencyMatrix;
    AdjacencyList adjacencyList;
    IncidenceMatrix incidenceMatrix;

    int countVertex;

public:
    Graph() : countVertex(0) {}

    Graph(int vertexCount) : countVertex(0) {
        init(vertexCount);
    }

    Graph(const Graph&) = delete;
    Graph& operator=(const Graph&) = delete;

    void init(int vertexCount) {
        if (vertexCount < 0) {
            throw std::invalid_argument("Invalid vertex count");
        }

        vertices = DynamicArray<Vertex>();
        edges = DynamicArray<Edge>();

        countVertex = vertexCount;

        adjacencyMatrix.init(vertexCount);
        adjacencyList.init(vertexCount);
        incidenceMatrix.init(vertexCount);

        for (int i = 0; i < vertexCount; i++) {
            Vertex vertex;
            vertex.index = i;
            vertex.name = "";

            vertices.pushBack(vertex);
        }
    }

    void setVertex(int index, const std::string& name) {
        if (index < 0 || index >= countVertex) {
            throw std::out_of_range("Invalid vertex index");
        }

        // Проверка уникальности имени
        for (int i = 0; i < countVertex; i++) {
            if (i != index && vertices.get(i).name == name) {
                throw std::invalid_argument("Duplicate vertex name");
            }
        }

        vertices.get(index).name = name;
    }

    bool addEdge(int firstIndex, int secondIndex, int weight) {
        if (firstIndex < 0 || firstIndex >= countVertex ||
            secondIndex < 0 || secondIndex >= countVertex) {
            return false;
        }

        if (firstIndex == secondIndex || weight <= 0 || weight > 1023) {
            return false;
        }

        if (adjacencyMatrix.hasEdge(firstIndex, secondIndex)) {
            return false;
        }

        Edge edge;
        edge.indexVertexFrom = firstIndex;
        edge.indexVertexTo = secondIndex;
        edge.weight = weight;

        edges.pushBack(edge);

        adjacencyMatrix.setWeight(firstIndex, secondIndex, weight);

        adjacencyList.addNeighbor(firstIndex, secondIndex, weight);
        adjacencyList.addNeighbor(secondIndex, firstIndex, weight);

        incidenceMatrix.addEdge(firstIndex, secondIndex);

        return true;
    }

    const Vertex& getVertex(int index) const {
        if (index < 0 || index >= countVertex) {
            throw std::out_of_range("Invalid vertex index");
        }

        return vertices.get(index);
    }

    Edge& getEdge(int index) {
        if (index < 0 || index >= edges.size()) {
            throw std::out_of_range("Invalid edge index");
        }

        return edges.get(index);
    }

    int getWeight(int firstIndex, int secondIndex) {
        return adjacencyMatrix.getWeight(firstIndex, secondIndex);
    }

    bool hasEdge(int firstIndex, int secondIndex) {
        return adjacencyMatrix.hasEdge(firstIndex, secondIndex);
    }

    int getVertexCount() {
        return countVertex;
    }

    int getEdgeCount() const {
        return edges.size();
    }

    AdjacencyMatrix& getAdjacencyMatrix() {
        return adjacencyMatrix;
    }

    AdjacencyList& getAdjacencyList() {
        return adjacencyList;
    }

    IncidenceMatrix& getIncidenceMatrix() {
        return incidenceMatrix;
    }
};
