#include "Graph.hpp"

#include <ostream>
#include <stdexcept>
#include <tuple>

namespace ariel {

namespace {

bool isSymmetric(const Matrix& matrix) {
    for (std::size_t i = 0; i < matrix.size(); ++i) {
        for (std::size_t j = 0; j < i; ++j) {
            if (matrix[i][j] != matrix[j][i]) return false;
        }
    }
    return true;
}

} // namespace

Graph::Graph(bool directed) : directed_(directed) {}

void Graph::loadGraph(const Matrix& matrix) {
    for (const auto& row : matrix) {
        if (row.size() != matrix.size()) throw std::invalid_argument("The matrix is not square");
    }
    if (!directed_ && !isSymmetric(matrix)) {
        throw std::invalid_argument("The matrix of an undirected graph must be symmetric");
    }
    matrix_ = matrix;
}

bool Graph::isWeighted() const {
    for (const auto& row : matrix_) {
        for (int weight : row) {
            if (weight != 0 && weight != 1) return true;
        }
    }
    return false;
}

bool Graph::hasNegativeWeight() const {
    for (const auto& row : matrix_) {
        for (int weight : row) {
            if (weight < 0) return true;
        }
    }
    return false;
}

std::size_t Graph::countEdges() const {
    std::size_t count = 0;
    for (std::size_t i = 0; i < size(); ++i) {
        for (std::size_t j = directed_ ? 0 : i; j < size(); ++j) {
            if (matrix_[i][j] != 0) ++count;
        }
    }
    return count;
}

Graph Graph::transpose() const {
    Graph result(directed_);
    result.matrix_ = matrix_;
    for (std::size_t i = 0; i < size(); ++i) {
        for (std::size_t j = 0; j < size(); ++j) result.matrix_[j][i] = matrix_[i][j];
    }
    return result;
}

void Graph::requireSameSize(const Graph& other) const {
    if (size() != other.size()) throw std::invalid_argument("The graphs have different numbers of vertices");
}

template <typename Change>
Graph& Graph::changeEdges(Change change) {
    for (auto& row : matrix_) {
        for (int& weight : row) {
            if (weight != 0) weight = change(weight);
        }
    }
    return *this;
}

Graph Graph::operator-() const {
    return Graph(*this) *= -1;
}

Graph& Graph::operator+=(const Graph& other) {
    requireSameSize(other);
    for (std::size_t i = 0; i < size(); ++i) {
        for (std::size_t j = 0; j < size(); ++j) matrix_[i][j] += other.matrix_[i][j];
    }
    directed_ = directed_ || other.directed_;
    return *this;
}

Graph& Graph::operator-=(const Graph& other) {
    return *this += -other;
}

Graph& Graph::operator*=(int factor) {
    return changeEdges([factor](int weight) { return weight * factor; });
}

Graph& Graph::operator/=(int divisor) {
    if (divisor == 0) throw std::invalid_argument("Division by zero");
    return changeEdges([divisor](int weight) { return weight / divisor; });
}

Graph& Graph::operator++() {
    return changeEdges([](int weight) { return weight + 1; });
}

Graph Graph::operator++(int) {
    Graph before = *this;
    ++*this;
    return before;
}

Graph& Graph::operator--() {
    return changeEdges([](int weight) { return weight - 1; });
}

Graph Graph::operator--(int) {
    Graph before = *this;
    --*this;
    return before;
}

Graph operator*(const Graph& a, const Graph& b) {
    a.requireSameSize(b);
    const std::size_t n = a.size();
    Graph result(a.directed_ || b.directed_);
    result.matrix_.assign(n, std::vector<int>(n, 0));
    for (std::size_t i = 0; i < n; ++i) {
        for (std::size_t k = 0; k < n; ++k) {
            for (std::size_t j = 0; j < n; ++j) result.matrix_[i][j] += a.matrix_[i][k] * b.matrix_[k][j];
        }
    }
    // The product of two symmetric matrices does not have to be symmetric
    if (!isSymmetric(result.matrix_)) result.directed_ = true;
    return result;
}

bool operator==(const Graph& a, const Graph& b) {
    return a.directed_ == b.directed_ && a.matrix_ == b.matrix_;
}

bool operator<(const Graph& a, const Graph& b) {
    const std::size_t edgesOfA = a.countEdges(), edgesOfB = b.countEdges();
    const std::size_t sizeOfA = a.size(), sizeOfB = b.size();
    return std::tie(sizeOfA, edgesOfA, a.matrix_, a.directed_) < std::tie(sizeOfB, edgesOfB, b.matrix_, b.directed_);
}

std::ostream& operator<<(std::ostream& out, const Graph& graph) {
    for (const auto& row : graph.matrix_) {
        for (std::size_t j = 0; j < row.size(); ++j) out << (j == 0 ? "" : " ") << row[j];
        out << '\n';
    }
    return out;
}

} // namespace ariel
