#pragma once

#include "DynamicArray.h"
#include "Nodes.h"
#include "AdjacencyMatrix.h"
#include "AdjacencyList.h"
#include "IncidenceMatrix.h"
#include "Stack.h"
#include "Queue.h"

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


    DynamicArray<int> bfs(int start) {
        if (start < 0 || start >= countVertex) {
            throw std::out_of_range("Invalid start vertex");
        }

        DynamicArray<int> order;
        DynamicArray<bool> visited;
        for (int i = 0; i < countVertex; i++) {
            visited.pushBack(false);
        }

        Queue<int> queue;
        visited.set(start, true);
        queue.push(start);

        while (!queue.isEmpty()) {
            int vertex = queue.front();
            queue.pop();
            order.pushBack(vertex);

            AdjacencyList::NeighborNode* node = adjacencyList.getHead(vertex);
            while (node != nullptr) {
                if (!visited.get(node->vertexIndex)) {
                    visited.set(node->vertexIndex, true);
                    queue.push(node->vertexIndex);
                }
                node = node->next;
            }
        }

        return order;
    }

    DynamicArray<int> dfs(int start) {
        if (start < 0 || start >= countVertex) {
            throw std::out_of_range("Invalid start vertex");
        }

        DynamicArray<int> order;
        DynamicArray<bool> visited;
        for (int i = 0; i < countVertex; i++) {
            visited.pushBack(false);
        }

        Stack<int> stack;
        stack.push(start);

        while (!stack.isEmpty()) {
            int vertex = stack.top();
            stack.pop();

            if (visited.get(vertex)) {
                continue;
            }

            visited.set(vertex, true);
            order.pushBack(vertex);

            for (int next = countVertex - 1; next >= 0; next--) {
                if (adjacencyMatrix.hasEdge(vertex, next) && !visited.get(next)) {
                    stack.push(next);
                }
            }
        }

        return order;
    }

    bool isConnected() {
        if (countVertex == 0) {
            return false;
        }

        return bfs(0).size() == countVertex;
    }

    const Vertex& getVertex(int index) const {
        if (index < 0 || index >= countVertex) {
            throw std::out_of_range("Invalid vertex index");
        }

        return vertices.get(index);
    }

    const Edge& getEdge(int index) const {
        if (index < 0 || index >= edges.size()) {
            throw std::out_of_range("Invalid edge index");
        }

        return edges.get(index);
    }

    int getWeight(int firstIndex, int secondIndex) const {
    return adjacencyMatrix.getWeight(firstIndex, secondIndex);
}

    int getVertexCount() const {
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

    bool hasEdge(int firstIndex, int secondIndex) const {
        return adjacencyMatrix.hasEdge(firstIndex, secondIndex);
    }
};
