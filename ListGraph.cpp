#include "ListGraph.h"
#include <stdexcept>

ListGraph::ListGraph(int verticesCount) : adj(verticesCount) {}

ListGraph::ListGraph(const IGraph& other) : adj(other.VerticesCount()) {
    for (int from = 0; from < other.VerticesCount(); ++from) {
        for (int to : other.GetNextVertices(from)) {
            AddEdge(from, to);
        }
    }
}

void ListGraph::CheckVertex(int v) const {
    if (v < 0 || v >= (int)adj.size()) {
        throw std::out_of_range("vertex out of range");
    }
}

void ListGraph::AddEdge(int from, int to) {
    CheckVertex(from);
    CheckVertex(to);
    adj[from].push_back(to);
}

int ListGraph::VerticesCount() const {
    return (int)adj.size();
}

std::vector<int> ListGraph::GetNextVertices(int vertex) const {
    CheckVertex(vertex);
    return adj[vertex];
}

std::vector<int> ListGraph::GetPrevVertices(int vertex) const {
    CheckVertex(vertex);
    std::vector<int> prev;
    prev.reserve(16);

    for (int from = 0; from < (int)adj.size(); ++from) {
        for (int to : adj[from]) {
            if (to == vertex) {
                prev.push_back(from);
            }
        }
    }
    return prev;
}
