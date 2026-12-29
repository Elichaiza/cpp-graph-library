#include "doctest.h"

#include "Graph.hpp"

#include <sstream>
#include <stdexcept>

using namespace ariel;

namespace {

Graph make(const Matrix& matrix, bool directed = false) {
    Graph graph(directed);
    graph.loadGraph(matrix);
    return graph;
}

const Matrix LINE = {{0, 1, 0}, {1, 0, 1}, {0, 1, 0}};
const Matrix TRIANGLE = {{0, 1, 1}, {1, 0, 2}, {1, 2, 0}};

} // namespace

TEST_CASE("Invalid matrices are rejected, and the old graph is kept") {
    Graph graph = make(LINE);
    CHECK_THROWS_AS(graph.loadGraph({{0, 1}, {1, 0}, {1, 1}}), std::invalid_argument);
    CHECK_THROWS_AS(graph.loadGraph({{0, 1}, {0, 0}}), std::invalid_argument);
    CHECK(graph == make(LINE));
    CHECK_NOTHROW(make({{0, 1}, {0, 0}}, true));
}

TEST_CASE("Addition and subtraction do not change the operands") {
    const Graph a = make(LINE), b = make(TRIANGLE);
    CHECK(a + b == make({{0, 2, 1}, {2, 0, 3}, {1, 3, 0}}));
    CHECK(b - a == make({{0, 0, 1}, {0, 0, 1}, {1, 1, 0}}));
    CHECK(a == make(LINE));
    CHECK(b == make(TRIANGLE));

    Graph c = a;
    c += b;
    c -= b;
    CHECK(c == a);
    CHECK(+a == a);
    CHECK(-a == make({{0, -1, 0}, {-1, 0, -1}, {0, -1, 0}}));
}

TEST_CASE("Multiplying and dividing by a number") {
    const Graph a = make(LINE);
    CHECK(a * 4 == make({{0, 4, 0}, {4, 0, 4}, {0, 4, 0}}));
    CHECK(4 * a == a * 4);
    CHECK(a * 4 / 4 == a);
    CHECK_THROWS_AS(a / 0, std::invalid_argument);
}

TEST_CASE("Matrix product") {
    const Graph product = make(LINE) * make(TRIANGLE);
    CHECK(product == make({{1, 0, 2}, {1, 3, 1}, {1, 0, 2}}, true));
    CHECK(product.isDirected());
}

TEST_CASE("Increment and decrement change only existing edges") {
    Graph graph = make(LINE);
    const Graph before = graph;
    const Graph larger = make({{0, 2, 0}, {2, 0, 2}, {0, 2, 0}});
    CHECK(graph++ == before);
    CHECK(graph == larger);
    CHECK(graph-- == larger);
    CHECK(graph == before);
    CHECK(++graph == larger);
    CHECK(--graph == before);
}

TEST_CASE("Graphs of different sizes cannot be combined") {
    Graph small = make({{0, 1}, {1, 0}});
    const Graph large = make(LINE);
    CHECK_THROWS_AS(small + large, std::invalid_argument);
    CHECK_THROWS_AS(small - large, std::invalid_argument);
    CHECK_THROWS_AS(small * large, std::invalid_argument);
    CHECK_THROWS_AS(small += large, std::invalid_argument);
}

TEST_CASE("Comparison is a consistent order") {
    const Graph graphs[] = {make({{0, 1}, {1, 0}}), make(LINE), make({{0, 5, 0}, {5, 0, 1}, {0, 1, 0}}),
                            make(TRIANGLE), make(TRIANGLE, true)};
    for (const Graph& a : graphs) {
        for (const Graph& b : graphs) {
            CHECK((a < b) + (a == b) + (a > b) == 1); // exactly one of the three
            CHECK((a <= b) == !(a > b));
            CHECK((a >= b) == !(a < b));
            CHECK((a != b) == !(a == b));
        }
    }
    CHECK(graphs[0] < graphs[1]); // fewer vertices
    CHECK(graphs[1] < graphs[3]); // fewer edges
    CHECK(graphs[1] < graphs[2]); // smaller weights
}

TEST_CASE("Properties and printing") {
    CHECK_FALSE(make(LINE).isWeighted());
    CHECK(make(TRIANGLE).isWeighted());
    CHECK((-make(LINE)).hasNegativeWeight());
    CHECK(make(TRIANGLE).countEdges() == 3);
    CHECK(make(TRIANGLE, true).countEdges() == 6);
    CHECK(make({{0, 7}, {0, 0}}, true).transpose() == make({{0, 0}, {7, 0}}, true));

    std::ostringstream out;
    out << make({{0, 1}, {1, 0}});
    CHECK(out.str() == "0 1\n1 0\n");
}
