#pragma once
#include <stdexcept>

class AdjacencyList {
public:
    struct NeighborNode {
        int vertexIndex;
        int weight;
        NeighborNode* next;

        NeighborNode(int index, int w) : vertexIndex(index), weight(w), next(nullptr) {}
    };

private:
    NeighborNode** heads;
    int countVertex;

public:
    AdjacencyList() : heads(nullptr), countVertex(0) {}

    AdjacencyList(int count) : heads(nullptr), countVertex(0) {
        init(count);
    }

    AdjacencyList(const AdjacencyList&) = delete;
    AdjacencyList& operator=(const AdjacencyList&) = delete;

    void init(int count) {
        if (count < 0) {
            throw new std::invalid_argument("Invalid vertex count");
        }

        clear();

        countVertex = count;

        if (count == 0) {
            return;
        }

        heads = new NeighborNode * [countVertex];

        for (int i = 0; i < countVertex; i++) {
            heads[i] = nullptr;
        }
    }

    void addNeighbor(int vertexIndex, int neighborIndex, int weight) {
        if (vertexIndex < 0 || vertexIndex >= countVertex ||
            neighborIndex < 0 || neighborIndex >= countVertex || weight <= 0 || weight > 1023) {
            return;
        }

        NeighborNode* current = heads[vertexIndex];

        while (current != nullptr) {
            if (current->vertexIndex == neighborIndex) {
                current->weight = weight;
                return;
            }

            current = current->next;
        }

        NeighborNode* newNode = new NeighborNode(neighborIndex, weight);

        newNode->next = heads[vertexIndex];
        heads[vertexIndex] = newNode;
    }

    NeighborNode* getHead(int vertexIndex) const {
        if (vertexIndex < 0 || vertexIndex >= countVertex) {
            return nullptr;
        }

        return heads[vertexIndex];
    }

    int getWeight(int vertexIndex, int neighborIndex) const {
        NeighborNode* current = getHead(vertexIndex);

        while (current != nullptr) {
            if (current->vertexIndex == neighborIndex) {
                return current->weight;
            }

            current = current->next;
        }

        return 0;
    }

    bool hasEdge(int vertexIndex, int neighborIndex) const {
        return getWeight(vertexIndex, neighborIndex) != 0;
    }

    int getVertexCount() const {
        return countVertex;
    }

    void clear() {
        if (heads != nullptr) {
            for (int i = 0; i < countVertex; i++) {
                NeighborNode* current = heads[i];

                while (current != nullptr) {
                    NeighborNode* temp = current;
                    current = current->next;
                    delete temp;
                }
            }

            delete[] heads;
        }

        heads = nullptr;
        countVertex = 0;
    }

    ~AdjacencyList() {
        clear();
    }
};
