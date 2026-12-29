#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP

#include "Graph.hpp"

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace ariel {

using Path = std::vector<std::size_t>;

struct NegativeCycleError : std::runtime_error {
    NegativeCycleError() : std::runtime_error("The graph has a negative cycle") {}
};

namespace algorithms {

// For a directed graph this checks strong connectivity: every vertex reaches every other one
bool isConnected(const Graph& graph);

// The vertices of the shortest path, or an empty path if there is none.
// Uses BFS without weights, Dijkstra with positive weights, and Bellman-Ford with negative ones.
// Throws NegativeCycleError if a negative cycle can be reached from the start.
Path shortestPath(const Graph& graph, std::size_t from, std::size_t to);

// The vertices of one cycle, starting and ending at the same vertex, or an empty path
Path findCycle(const Graph& graph);

// Two groups with every edge going between them, or nothing if there is no such division
std::optional<std::pair<Path, Path>> findBipartition(const Graph& graph);

// An undirected edge with a negative weight is a negative cycle, because it can be crossed back and forth
bool hasNegativeCycle(const Graph& graph);

std::string toString(const Path& path); // for example "0->2->3"

} // namespace algorithms
} // namespace ariel

#endif
