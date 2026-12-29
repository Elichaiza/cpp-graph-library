#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <cstddef>
#include <iosfwd>
#include <vector>

namespace ariel {

using Matrix = std::vector<std::vector<int>>;

// A graph stored as an adjacency matrix. A weight of 0 means that there is no edge.
class Graph {
public:
    explicit Graph(bool directed = false);

    // Throws std::invalid_argument if the matrix is not square,
    // or if the graph is undirected and the matrix is not symmetric.
    void loadGraph(const Matrix& matrix);

    std::size_t size() const { return matrix_.size(); }
    bool isDirected() const { return directed_; }
    bool isWeighted() const;         // is there an edge with a weight other than 1?
    bool hasNegativeWeight() const;
    std::size_t countEdges() const;  // an undirected edge counts once
    int weight(std::size_t from, std::size_t to) const { return matrix_.at(from).at(to); }
    Graph transpose() const;

    // Arithmetic works on the matrices. Graphs of different sizes throw std::invalid_argument.
    Graph operator+() const { return *this; }
    Graph operator-() const;
    Graph& operator+=(const Graph& other);
    Graph& operator-=(const Graph& other);
    Graph& operator*=(int factor);
    Graph& operator/=(int divisor);  // throws std::invalid_argument on 0

    // Adds or subtracts 1 from the weight of every existing edge
    Graph& operator++();
    Graph operator++(int);
    Graph& operator--();
    Graph operator--(int);

    friend Graph operator*(const Graph& a, const Graph& b); // matrix product

    // Equal graphs have the same matrix and the same direction
    friend bool operator==(const Graph& a, const Graph& b);
    // Order: fewer vertices first, then fewer edges, then the matrices in dictionary order
    friend bool operator<(const Graph& a, const Graph& b);

    friend std::ostream& operator<<(std::ostream& out, const Graph& graph);

private:
    void requireSameSize(const Graph& other) const;
    template <typename Change> Graph& changeEdges(Change change);

    bool directed_;
    Matrix matrix_;
};

inline Graph operator+(Graph a, const Graph& b) { return a += b; }
inline Graph operator-(Graph a, const Graph& b) { return a -= b; }
inline Graph operator*(Graph graph, int factor) { return graph *= factor; }
inline Graph operator*(int factor, Graph graph) { return graph *= factor; }
inline Graph operator/(Graph graph, int divisor) { return graph /= divisor; }

inline bool operator!=(const Graph& a, const Graph& b) { return !(a == b); }
inline bool operator>(const Graph& a, const Graph& b) { return b < a; }
inline bool operator<=(const Graph& a, const Graph& b) { return !(b < a); }
inline bool operator>=(const Graph& a, const Graph& b) { return !(a < b); }

} // namespace ariel

#endif
