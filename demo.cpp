#include "Algorithms.hpp"

#include <iostream>

using namespace ariel;

int main() {
    Graph roads;
    roads.loadGraph({
        {0, 4, 1, 0},
        {4, 0, 2, 5},
        {1, 2, 0, 0},
        {0, 5, 0, 0},
    });

    std::cout << "Shortest path from 0 to 3: " << algorithms::toString(algorithms::shortestPath(roads, 0, 3)) << '\n';
    std::cout << "Connected: " << (algorithms::isConnected(roads) ? "yes" : "no") << '\n';
    std::cout << "A cycle: " << algorithms::toString(algorithms::findCycle(roads)) << '\n';
    std::cout << "Twice the weights:\n" << roads * 2;
}
