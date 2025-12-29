#include "ArcGraph.h"
#include <stdexcept>

ArcGraph::ArcGraph(int verticesCount) : n(verticesCount) {}

ArcGraph::ArcGraph(const IGraph& other) : n(other.VerticesCount()) {
    for (int from = 0; from < other.VerticesCount(); ++from) {
        for (int to : other.GetNextVertices(from)) {
            AddEdge(from, to);
        }
    }
}

void ArcGraph::CheckVertex(int v) const {
    if (v < 0 || v >= n) {
        throw std::out_of_range("vertex out of range");
    }
}

void ArcGraph::AddEdge(int from, int to) {
    CheckVertex(from);
    CheckVertex(to);
    edges.push_back({from, to});
}

int ArcGraph::VerticesCount() const {
    return n;
}

std::vector<int> ArcGraph::GetNextVertices(int vertex) const {
    CheckVertex(vertex);
    std::vector<int> next;
    for (const auto& e : edges) {
        if (e.first == vertex) next.push_back(e.second);
    }
    return next;
}

std::vector<int> ArcGraph::GetPrevVertices(int vertex) const {
    CheckVertex(vertex);
    std::vector<int> prev;
    for (const auto& e : edges) {
        if (e.second == vertex) prev.push_back(e.first);
    }
    return prev;
}
