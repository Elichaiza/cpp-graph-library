#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"

#include "Algorithms.hpp"

#include <random>

using namespace ariel;
using namespace ariel::algorithms;

namespace {

Graph make(const Matrix& matrix, bool directed = false) {
    Graph graph(directed);
    graph.loadGraph(matrix);
    return graph;
}

const Matrix LINE = {{0, 1, 0}, {1, 0, 1}, {0, 1, 0}};
const Matrix TRIANGLE_AND_ONE_ALONE = {{0, 1, 1, 0}, {1, 0, 1, 0}, {1, 1, 0, 0}, {0, 0, 0, 0}};

long long length(const Graph& graph, const Path& path) {
    long long total = 0;
    for (std::size_t i = 1; i < path.size(); ++i) {
        REQUIRE(graph.weight(path[i - 1], path[i]) != 0);
        total += graph.weight(path[i - 1], path[i]);
    }
    return total;
}

} // namespace

TEST_CASE("Connectivity") {
    CHECK(isConnected(Graph()));
    CHECK(isConnected(make(LINE)));
    CHECK_FALSE(isConnected(make(TRIANGLE_AND_ONE_ALONE)));
    CHECK_FALSE(isConnected(make({{0, 1}, {0, 0}}, true))); // no way back
    CHECK(isConnected(make({{0, 1, 0}, {0, 0, 1}, {1, 0, 0}}, true)));
}

TEST_CASE("Shortest path without weights, with weights, and with negative weights") {
    CHECK(shortestPath(make(LINE), 0, 2) == Path{0, 1, 2});
    CHECK(shortestPath(make(LINE), 1, 1) == Path{1});
    CHECK(shortestPath(make(TRIANGLE_AND_ONE_ALONE), 0, 3).empty());
    CHECK(shortestPath(make({{0, 9, 2}, {9, 0, 3}, {2, 3, 0}}), 0, 1) == Path{0, 2, 1});
    CHECK(shortestPath(make({{0, 4, 5}, {0, 0, 0}, {0, -3, 0}}, true), 0, 1) == Path{0, 2, 1});
    CHECK_THROWS_AS(shortestPath(make(LINE), 0, 3), std::out_of_range);
}

TEST_CASE("Shortest paths match Floyd-Warshall on random graphs") {
    std::mt19937 random(1);
    for (int round = 0; round < 200; ++round) {
        const std::size_t n = 2 + random() % 6;
        const bool directed = random() % 2;
        Matrix matrix(n, std::vector<int>(n, 0));
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) {
                if (i == j || random() % 2) continue;
                // Negative weights only forward (i < j), so they cannot close a negative cycle
                const int weight = 1 + static_cast<int>(random() % 9);
                matrix[i][j] = directed && i < j && round % 2 ? 1 - weight : weight;
                if (directed && i > j && round % 2) matrix[i][j] = 0;
                if (!directed) matrix[j][i] = matrix[i][j];
            }
        }
        const Graph graph = make(matrix, directed);

        const long long infinite = 1000000;
        std::vector<std::vector<long long>> best(n, std::vector<long long>(n, infinite));
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) {
                if (graph.weight(i, j) != 0) best[i][j] = graph.weight(i, j);
            }
            best[i][i] = 0;
        }
        for (std::size_t k = 0; k < n; ++k) {
            for (std::size_t i = 0; i < n; ++i) {
                for (std::size_t j = 0; j < n; ++j) {
                    if (best[i][k] < infinite && best[k][j] < infinite) {
                        best[i][j] = std::min(best[i][j], best[i][k] + best[k][j]);
                    }
                }
            }
        }
        for (std::size_t i = 0; i < n; ++i) {
            for (std::size_t j = 0; j < n; ++j) {
                const Path path = shortestPath(graph, i, j);
                CHECK(path.empty() == (best[i][j] == infinite));
                if (!path.empty()) CHECK(length(graph, path) == best[i][j]);
            }
        }
    }
}

TEST_CASE("Negative cycles") {
    const Graph cycle = make({{0, 1, 0}, {0, 0, -3}, {1, 0, 0}}, true);
    CHECK(hasNegativeCycle(cycle));
    CHECK_THROWS_AS(shortestPath(cycle, 0, 2), NegativeCycleError);
    CHECK_FALSE(hasNegativeCycle(make({{0, 4, 5}, {0, 0, 0}, {0, -3, 0}}, true)));
    CHECK(hasNegativeCycle(make({{0, -1}, {-1, 0}})));
    // The cycle 1-2 cannot be reached from 0, but it is still in the graph
    CHECK(hasNegativeCycle(make({{0, 0, 0}, {0, 0, -2}, {0, 1, 0}}, true)));
}

TEST_CASE("Cycles") {
    CHECK(findCycle(make(LINE)).empty());
    CHECK(findCycle(make(TRIANGLE_AND_ONE_ALONE)) == Path{0, 1, 2, 0});
    CHECK(findCycle(make({{0, 1}, {1, 0}}, true)) == Path{0, 1, 0});
    CHECK(findCycle(make({{0, 1, 1}, {0, 0, 1}, {0, 0, 0}}, true)).empty());
    // 0 leads to the cycle but is not a part of it
    CHECK(findCycle(make({{0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}, {0, 1, 0, 0}}, true)) == Path{1, 2, 3, 1});
}

TEST_CASE("Bipartite graphs") {
    const auto groups = findBipartition(make(LINE));
    REQUIRE(groups.has_value());
    CHECK(groups->first == Path{0, 2});
    CHECK(groups->second == Path{1});
    CHECK_FALSE(findBipartition(make(TRIANGLE_AND_ONE_ALONE)).has_value());
    // A directed triangle in which 2 is found through an edge that points at it
    CHECK_FALSE(findBipartition(make({{0, 1, 0}, {0, 0, 0}, {1, 1, 0}}, true)).has_value());
}

TEST_CASE("Paths as text") {
    CHECK(toString({0, 2, 3}) == "0->2->3");
    CHECK(toString({}) == "");
}
