#pragma once
#include "DynamicArray.h"
#include "Nodes.h"

class Kruskal {
private:
	int summaryWeight;
	DynamicArray<Edge> edges;
public:
	void sortEdges();
	
	void buildMST();
	
	int getSummaryWeight() {
		return summaryWeight;
	}

	DynamicArray<Edge> getMSTEdges();
	
};