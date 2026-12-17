#pragma once
#include <string>

struct Vertex {
	int index;
	std::string name;
};

struct Edge {
	int indexVertexFrom;
	int indexVertexTo;
	int weight;
};