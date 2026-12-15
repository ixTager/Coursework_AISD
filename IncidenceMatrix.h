#pragma once
#include "DynamicArray.h"

class IncidenceMatrix {
private:
	int countVertex;
	int countEdges;
	DynamicArray<DynamicArray<int>> values;

public:
	IncidenceMatrix() : countVertex(0), countEdges(0) {}
	
	int getValue() {}

	void setIncident() {}
};