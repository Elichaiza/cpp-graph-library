# C++ graph library

A small C++ library that adds, multiplies and compares graphs with ordinary operators, and finds shortest paths, cycles and two-group divisions in them.

**Built with:** C++17, operator overloading, doctest, Make, GitHub Actions

**What it does**

- Lets graphs behave like numbers: `a + b`, `a * 3`, `a == b`, `++a`
- Picks the shortest-path algorithm that fits the graph: BFS, Dijkstra or Bellman-Ford
- Finds a cycle, detects negative cycles, and checks whether a graph is connected or bipartite
- Reports invalid input with exceptions instead of stopping the program

*I wrote the original version as two university assignments in Systems Programming 2 at Ariel University. This is a corrected and reworked version with tests.*

## How it works

A graph is stored as an adjacency matrix: the number in row `i` and column `j` is the weight of the edge from `i` to `j`, and 0 means that there is no edge. The operators work on these matrices, and the algorithms only read them.

```mermaid
flowchart TD
    A[shortestPath] --> B{Any negative weight?}
    B -- yes --> C[Bellman-Ford]
    B -- no --> D{Any weight other than 1?}
    D -- yes --> E[Dijkstra]
    D -- no --> F[BFS]
    C --> G{Negative cycle?}
    G -- yes --> H[NegativeCycleError]
    G -- no --> I[Path]
    E --> I
    F --> I
```

## Technical details

### Example

```cpp
#include "Algorithms.hpp"
using namespace ariel;

Graph roads;
roads.loadGraph({{0, 4, 1, 0},
                 {4, 0, 2, 5},
                 {1, 2, 0, 0},
                 {0, 5, 0, 0}});

Path path = algorithms::shortestPath(roads, 0, 3);
std::cout << algorithms::toString(path);  // 0->2->1->3
std::cout << roads * 2;                   // the matrix with doubled weights
```

### Operators

| Operators | Meaning |
| --- | --- |
| `+` `-` `+=` `-=` | Add or subtract the weights of two graphs of the same size |
| `* number` `/ number` | Change every weight. Division drops the remainder |
| `graph * graph` | Matrix product |
| `++` `--` | Add or subtract 1 on existing edges only |
| `==` `!=` | Same matrix and same direction |
| `<` `>` `<=` `>=` | Fewer vertices first, then fewer edges, then the matrices in dictionary order |

An edge whose weight becomes 0 disappears, because 0 means that there is no edge.

### Algorithms

| Function | Result |
| --- | --- |
| `shortestPath` | The vertices on the path, or an empty path |
| `isConnected` | For a directed graph, whether every vertex can reach every other one |
| `findCycle` | The vertices of one cycle, or an empty path |
| `hasNegativeCycle` | Whether there is a negative cycle anywhere in the graph |
| `findBipartition` | Two groups with every edge between them, or nothing |

### Run

You need `make` and a C++17 compiler.

```
make        # builds and runs the demo
make test   # builds and runs the tests
```

The tests also compare the shortest paths with a separate Floyd-Warshall calculation on 200 random graphs.

### Limits

- A matrix takes space for every pair of vertices, so the library suits small or dense graphs.
- Weights are `int`, and overflow in the operators is not checked.
- In an undirected graph, one negative edge already counts as a negative cycle, because it can be crossed back and forth.

[doctest](https://github.com/doctest/doctest) is included in `tests/doctest.h` under the MIT license.
