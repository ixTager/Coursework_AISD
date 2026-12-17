#pragma once

#include "DynamicArray.h"
#include "Nodes.h"
#include "Graph.h"
#include "DisjointSet.h"
#include "MergeSort.h"

class Kruskal {
private:
    Graph* graph;

    DynamicArray<Edge> edges;
    DynamicArray<Edge> mstEdges;

    int summaryWeight;
    bool isConnected;

public:
    Kruskal(Graph& graph) : graph(&graph), summaryWeight(0), isConnected(false) {}

    Kruskal(const Kruskal&) = delete;
    Kruskal& operator=(const Kruskal&) = delete;

    void sortEdges() {
        MergeSort::sort(edges);
    }

    bool buildMST() {
        edges = DynamicArray<Edge>();
        mstEdges = DynamicArray<Edge>();

        summaryWeight = 0;
        isConnected = false;

        int vertexCount = graph->getVertexCount();
        int edgeCount = graph->getEdgeCount();

        if (vertexCount == 0)
            return false;

        if (vertexCount == 1) {
            isConnected = true;
            return true;
        }

        for (int i = 0; i < edgeCount; i++) {
            edges.pushBack(graph->getEdge(i));
        }

        sortEdges();

        DisjointSet ds(vertexCount);

        for (int i = 0; i < edges.size(); i++) {
            Edge edge = edges.get(i);

            if (ds.Union(edge.indexVertexFrom, edge.indexVertexTo)) {
                mstEdges.pushBack(edge);

                summaryWeight += edge.weight;

                if (mstEdges.size() == vertexCount - 1) {
                    isConnected = true;
                    break;
                }
            }
        }

        return isConnected;
    }

    int getSummaryWeight() {
        return summaryWeight;
    }

    bool getIsConnected() {
        return isConnected;
    }

    DynamicArray<Edge>& getMSTEdges() {
        return mstEdges;
    }

};
