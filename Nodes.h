#pragma once
#include <iostream>

using namespace std;

struct Vertex {
	int index;
	string& name;
};

struct Edge {
	int indexVertexFrom;
	int indexVertexTo;
	int weight;
};