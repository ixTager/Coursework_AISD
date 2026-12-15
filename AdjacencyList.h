#pragma once
#include "Nodes.h"

class AdjacencyList {
private:
	Vertex neighorVertex;
	int weight;
	Vertex* next;
public:
	AdjacencyList() : weight(0) {}

	void addNeighbor() {}

	// getHead

	~AdjacencyList() {

	}
};