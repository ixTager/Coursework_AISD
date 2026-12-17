#include <iostream>
#include <sstream>
#include <string>

#include "graph.h"
#include "Kruskal.h"

int main() {
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cerr << "Error: empty input\n";
        return 1;
    }

    DynamicArray<std::string> names;
    std::istringstream firstLine(line);
    std::string token;

    while (firstLine >> token) {
        for (int i = 0; i < names.size(); i++) {
            if (names.get(i) == token) {
                std::cerr << "Error: duplicate vertex: " << token << '\n';
                return 1;
            }
        }
        names.pushBack(token);
    }

    int n = names.size();

    if (n == 0) {
        std::cerr << "Error: empty input\n";
        return 1;
    }
    if (n > 50) {
        std::cerr << "Error: invalid matrix\n";
        return 1;
    }

    Graph graph(n);
    for (int i = 0; i < n; i++)
        graph.setVertex(i, names.get(i));

    DynamicArray<std::string> input;
    input.pushBack(line);

    for (int i = 0; i < n; i++) {
        if (!std::getline(std::cin, line)) {
            std::cerr << "Error: invalid matrix\n";
            return 1;
        }
        input.pushBack(line);

        std::istringstream row(line);

        for (int j = 0; j < n; j++) {
            if (!(row >> token)) {
                std::cerr << "Error: invalid matrix\n";
                return 1;
            }

            std::stringstream converter(token);
            int value;
            char extra;

            if (!(converter >> value) || (converter >> extra) ||
                value < 0 || value > 1023) {
                std::cerr << "Error: invalid weight: " << token << '\n';
                return 1;
            }

            if (i < j && value != 0)
                graph.addEdge(i, j, static_cast<int>(value));
        }

        if (row >> token) {
            std::cerr << "Error: invalid matrix\n";
            return 1;
        }
    }

    while (std::getline(std::cin, line)) {
        std::istringstream extra(line);
        if (extra >> token) {
            std::cerr << "Error: invalid matrix\n";
            return 1;
        }
    }

    if (!graph.isConnected()) {
        std::cerr << "Error: graph is disconnected\n";
        return 1;
    }

    Kruskal kruskal(graph);
    if (!kruskal.buildMST()) {
        std::cerr << "Error: graph is disconnected\n";
        return 1;
    }

    DynamicArray<Edge> result;
    const DynamicArray<Edge>& mst = kruskal.getMSTEdges();

    for (int i = 0; i < mst.size(); i++) {
        Edge edge = mst.get(i);

        std::string first = graph.getVertex(edge.indexVertexFrom).name;
        std::string second = graph.getVertex(edge.indexVertexTo).name;

        if (first > second) {
            int temp = edge.indexVertexFrom;
            edge.indexVertexFrom = edge.indexVertexTo;
            edge.indexVertexTo = temp;
        }

        result.pushBack(edge);
    }

    for (int i = 1; i < result.size(); i++) {
        Edge current = result.get(i);
        int j = i - 1;

        while (j >= 0) {
            std::string a = graph.getVertex(current.indexVertexFrom).name;
            std::string b = graph.getVertex(current.indexVertexTo).name;
            std::string c = graph.getVertex(result.get(j).indexVertexFrom).name;
            std::string d = graph.getVertex(result.get(j).indexVertexTo).name;

            if (a > c || (a == c && b >= d))
                break;

            result.set(j + 1, result.get(j));
            j--;
        }

        result.set(j + 1, current);
    }

    for (int i = 0; i < input.size(); i++)
        std::cout << input.get(i) << '\n';

    std::cout << '\n';

    for (int i = 0; i < result.size(); i++) {
        const Edge& e = result.get(i);
        std::cout << graph.getVertex(e.indexVertexFrom).name << ' ' << graph.getVertex(e.indexVertexTo).name << '\n';
    }

    std::cout << kruskal.getSummaryWeight() << '\n';

    return 0;
}
