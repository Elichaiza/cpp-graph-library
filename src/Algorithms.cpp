#include "Algorithms.hpp"

#include <algorithm>
#include <functional>
#include <limits>
#include <queue>

namespace ariel {
namespace algorithms {

namespace {

constexpr long long INFINITE = std::numeric_limits<long long>::max();
constexpr std::size_t NONE = std::numeric_limits<std::size_t>::max();

struct Search {
    std::vector<long long> distance;
    std::vector<std::size_t> parent;

    Search(std::size_t vertices, std::size_t start) : distance(vertices, INFINITE), parent(vertices, NONE) {
        distance[start] = 0;
    }
};

Search bfs(const Graph& graph, std::size_t start) {
    Search search(graph.size(), start);
    std::queue<std::size_t> waiting;
    waiting.push(start);
    while (!waiting.empty()) {
        const std::size_t u = waiting.front();
        waiting.pop();
        for (std::size_t v = 0; v < graph.size(); ++v) {
            if (graph.weight(u, v) == 0 || search.distance[v] != INFINITE) continue;
            search.distance[v] = search.distance[u] + 1;
            search.parent[v] = u;
            waiting.push(v);
        }
    }
    return search;
}

Search dijkstra(const Graph& graph, std::size_t start) {
    Search search(graph.size(), start);
    using Entry = std::pair<long long, std::size_t>; // distance, vertex
    std::priority_queue<Entry, std::vector<Entry>, std::greater<Entry>> waiting;
    waiting.push({0, start});
    while (!waiting.empty()) {
        const auto [distance, u] = waiting.top();
        waiting.pop();
        if (distance > search.distance[u]) continue; // a shorter way was found since
        for (std::size_t v = 0; v < graph.size(); ++v) {
            const int weight = graph.weight(u, v);
            if (weight == 0 || distance + weight >= search.distance[v]) continue;
            search.distance[v] = distance + weight;
            search.parent[v] = u;
            waiting.push({search.distance[v], v});
        }
    }
    return search;
}

// One round of Bellman-Ford. Returns whether any distance became shorter.
bool relaxAllEdges(const Graph& graph, Search& search) {
    bool changed = false;
    for (std::size_t u = 0; u < graph.size(); ++u) {
        if (search.distance[u] == INFINITE) continue;
        for (std::size_t v = 0; v < graph.size(); ++v) {
            const int weight = graph.weight(u, v);
            if (weight == 0 || search.distance[u] + weight >= search.distance[v]) continue;
            search.distance[v] = search.distance[u] + weight;
            search.parent[v] = u;
            changed = true;
        }
    }
    return changed;
}

// With no negative cycle, n - 1 rounds are enough, so a change in round n proves that there is one
bool stillChangesAfterAllRounds(const Graph& graph, Search& search) {
    for (std::size_t round = 0; round < graph.size(); ++round) {
        if (!relaxAllEdges(graph, search)) return false;
    }
    return true;
}

Search bellmanFord(const Graph& graph, std::size_t start) {
    Search search(graph.size(), start);
    if (stillChangesAfterAllRounds(graph, search)) throw NegativeCycleError();
    return search;
}

bool reachesEverything(const Graph& graph) {
    const Search search = bfs(graph, 0);
    return std::find(search.distance.begin(), search.distance.end(), INFINITE) == search.distance.end();
}

enum class State { New, Active, Done };

// path holds the vertices from the root to u. When a cycle is found, it holds only the cycle.
bool findCycleFrom(const Graph& graph, std::size_t u, std::size_t parent, std::vector<State>& state, Path& path) {
    state[u] = State::Active;
    path.push_back(u);
    for (std::size_t v = 0; v < graph.size(); ++v) {
        if (graph.weight(u, v) == 0) continue;
        if (!graph.isDirected() && v == parent) continue; // the same edge, seen from its other end
        if (state[v] == State::Active) {
            path.erase(path.begin(), std::find(path.begin(), path.end(), v));
            path.push_back(v);
            return true;
        }
        if (state[v] == State::New && findCycleFrom(graph, v, u, state, path)) return true;
    }
    path.pop_back();
    state[u] = State::Done;
    return false;
}

} // namespace

bool isConnected(const Graph& graph) {
    if (graph.size() == 0) return true;
    return reachesEverything(graph) && (!graph.isDirected() || reachesEverything(graph.transpose()));
}

Path shortestPath(const Graph& graph, std::size_t from, std::size_t to) {
    if (from >= graph.size() || to >= graph.size()) throw std::out_of_range("No such vertex");

    const Search search = graph.hasNegativeWeight() ? bellmanFord(graph, from)
                          : graph.isWeighted()      ? dijkstra(graph, from)
                                                    : bfs(graph, from);
    if (search.distance[to] == INFINITE) return {};

    Path path;
    for (std::size_t v = to; v != NONE; v = search.parent[v]) path.push_back(v);
    std::reverse(path.begin(), path.end());
    return path;
}

Path findCycle(const Graph& graph) {
    std::vector<State> state(graph.size(), State::New);
    Path path;
    for (std::size_t v = 0; v < graph.size(); ++v) {
        if (state[v] == State::New && findCycleFrom(graph, v, NONE, state, path)) return path;
    }
    return {};
}

std::optional<std::pair<Path, Path>> findBipartition(const Graph& graph) {
    std::vector<int> group(graph.size(), -1);
    for (std::size_t start = 0; start < graph.size(); ++start) {
        if (group[start] != -1) continue;
        group[start] = 0;
        std::queue<std::size_t> waiting;
        waiting.push(start);
        while (!waiting.empty()) {
            const std::size_t u = waiting.front();
            waiting.pop();
            for (std::size_t v = 0; v < graph.size(); ++v) {
                // The direction of an edge does not matter here
                if (graph.weight(u, v) == 0 && graph.weight(v, u) == 0) continue;
                if (group[v] == group[u]) return std::nullopt;
                if (group[v] != -1) continue;
                group[v] = 1 - group[u];
                waiting.push(v);
            }
        }
    }

    std::pair<Path, Path> groups;
    for (std::size_t v = 0; v < graph.size(); ++v) (group[v] == 0 ? groups.first : groups.second).push_back(v);
    return groups;
}

bool hasNegativeCycle(const Graph& graph) {
    if (graph.size() == 0) return false;
    // Starting from every vertex at once finds a cycle in any part of the graph
    Search search(graph.size(), 0);
    std::fill(search.distance.begin(), search.distance.end(), 0);
    return stillChangesAfterAllRounds(graph, search);
}

std::string toString(const Path& path) {
    std::string text;
    for (std::size_t v : path) text += (text.empty() ? "" : "->") + std::to_string(v);
    return text;
}

} // namespace algorithms
} // namespace ariel
