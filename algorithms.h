#ifndef ALGORITHMS_H
#define ALGORITHMS_H
#include <chrono>

using namespace std;

const int MAX_SIZE = 500;
const int INF = MAX_SIZE * MAX_SIZE + 1;

struct Position {
    int row;
    int col;
};

struct Result {
    double executionTime = 0.0;
    int nodesVisited = 0;
    int nodesDiscovered = 0;
    int pathLength = -1;
    bool pathFound = false;
};

Result bfs(int grid[][MAX_SIZE], int rows, int cols, Position start, Position goal);

#endif