#include "MatrixGraph.h"
#include <stdexcept>

MatrixGraph::MatrixGraph(int verticesCount)
    : m(verticesCount, std::vector<int>(verticesCount, 0)) {}

MatrixGraph::MatrixGraph(const IGraph& other)
    : MatrixGraph(other.VerticesCount()) {
    for (int from = 0; from < other.VerticesCount(); ++from) {
        for (int to : other.GetNextVertices(from)) {
            AddEdge(from, to);
        }
    }
}

void MatrixGraph::CheckVertex(int v) const {
    if (v < 0 || v >= (int)m.size()) {
        throw std::out_of_range("vertex out of range");
    }
}

void MatrixGraph::AddEdge(int from, int to) {
    CheckVertex(from);
    CheckVertex(to);
    ++m[from][to];
}

int MatrixGraph::VerticesCount() const {
    return (int)m.size();
}

std::vector<int> MatrixGraph::GetNextVertices(int vertex) const {
    CheckVertex(vertex);
    std::vector<int> next;
    for (int to = 0; to < (int)m.size(); ++to) {
        for (int k = 0; k < m[vertex][to]; ++k) {
            next.push_back(to);
        }
    }
    return next;
}

std::vector<int> MatrixGraph::GetPrevVertices(int vertex) const {
    CheckVertex(vertex);
    std::vector<int> prev;
    for (int from = 0; from < (int)m.size(); ++from) {
        for (int k = 0; k < m[from][vertex]; ++k) {
            prev.push_back(from);
        }
    }
    return prev;
}
