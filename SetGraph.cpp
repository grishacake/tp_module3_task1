#include "SetGraph.h"
#include <stdexcept>

SetGraph::SetGraph(int verticesCount) : out(verticesCount) {}

SetGraph::SetGraph(const IGraph& other) : out(other.VerticesCount()) {
    for (int from = 0; from < other.VerticesCount(); ++from) {
        for (int to : other.GetNextVertices(from)) {
            AddEdge(from, to); // кратные ребра “схлопнутся”
        }
    }
}

void SetGraph::CheckVertex(int v) const {
    if (v < 0 || v >= (int)out.size()) {
        throw std::out_of_range("vertex out of range");
    }
}

void SetGraph::AddEdge(int from, int to) {
    CheckVertex(from);
    CheckVertex(to);
    out[from].insert(to);
}

int SetGraph::VerticesCount() const {
    return (int)out.size();
}

std::vector<int> SetGraph::GetNextVertices(int vertex) const {
    CheckVertex(vertex);
    std::vector<int> next;
    next.reserve(out[vertex].size());
    for (int to : out[vertex]) next.push_back(to);
    return next;
}

std::vector<int> SetGraph::GetPrevVertices(int vertex) const {
    CheckVertex(vertex);
    std::vector<int> prev;
    for (int from = 0; from < (int)out.size(); ++from) {
        if (out[from].find(vertex) != out[from].end()) {
            prev.push_back(from);
        }
    }
    return prev;
}
