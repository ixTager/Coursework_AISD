#pragma once
#include "DynamicArray.h"

class AdjacencyMatrix {
private:
	DynamicArray<DynamicArray<int>> arrayWeight;
	int countVertex;
public:
	AdjacencyMatrix() : countVertex(0) {}

	int getWeight() {
		return 0;
	}

	void setWeight() {

	}

	bool hasEdge() {}
};