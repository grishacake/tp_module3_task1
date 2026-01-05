#include <iostream>
#include "ListGraph.h"
#include "MatrixGraph.h"
#include "SetGraph.h"
#include "ArcGraph.h"

void mainBFS(const IGraph& graph, int start) {
    std::vector<bool> used(graph.VerticesCount(), false);
    std::vector<int> queue;

    queue.push_back(start);
    used[start] = true;

    for (size_t i = 0; i < queue.size(); ++i) {
        int v = queue[i];
        std::cout << v << " ";

        for (int to : graph.GetNextVertices(v)) {
            if (!used[to]) {
                used[to] = true;
                queue.push_back(to);
            }
        }
    }
}

void mainDFS(const IGraph& graph, int v, std::vector<bool>& used) {
    used[v] = true;
    std::cout << v << " ";

    for (int to : graph.GetNextVertices(v)) {
        if (!used[to]) {
            mainDFS(graph, to, used);
        }
    }
}

void runDFS(const IGraph& graph, int start) {
    std::vector<bool> used(graph.VerticesCount(), false);
    mainDFS(graph, start, used);
}

int main() {
    std::cout << "ListGraph\n";
    ListGraph listGraph(7);
    listGraph.AddEdge(0, 1);
    listGraph.AddEdge(0, 5);
    listGraph.AddEdge(1, 2);
    listGraph.AddEdge(1, 3);
    listGraph.AddEdge(1, 5);
    listGraph.AddEdge(1, 6);
    listGraph.AddEdge(3, 2);
    listGraph.AddEdge(3, 4);
    listGraph.AddEdge(3, 6);
    listGraph.AddEdge(5, 4);
    listGraph.AddEdge(5, 6);
    listGraph.AddEdge(6, 4);

    std::cout << "BFS: ";
    mainBFS(listGraph, 0);
    std::cout << "\nDFS: ";
    runDFS(listGraph, 0);
    std::cout << "\n";

    std::cout << "MatrixGraph\n";
    MatrixGraph matrixGraph(listGraph);
    std::cout << "BFS: ";
    mainBFS(matrixGraph, 0);
    std::cout << "\nDFS: ";
    runDFS(matrixGraph, 0);
    std::cout << "\n";

    std::cout << "ArcGraph\n";
    ArcGraph arcGraph(matrixGraph);
    std::cout << "BFS: ";
    mainBFS(arcGraph, 0);
    std::cout << "\nDFS: ";
    runDFS(arcGraph, 0);
    std::cout << "\n";

    std::cout << "SetGraph\n";
    SetGraph setGraph(arcGraph);
    std::cout << "BFS: ";
    mainBFS(setGraph, 0);
    std::cout << "\nDFS: ";
    runDFS(setGraph, 0);
    std::cout << "\n";

    return 0;
}
