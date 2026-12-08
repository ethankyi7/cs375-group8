#include "algorithms.h"
#include <queue>
#include <cstdlib>

struct AStarNode {
    int row;
    int col;
    int cost;
    int heuristic;

    bool operator<(const AStarNode& other) const {
        return (cost + heuristic) > (other.cost + other.heuristic); 
    }
};

int manhattan(int row, int col, Position goal) {
    return abs(row - goal.row) + abs(col - goal.col);
}

Result astar(int grid[][MAX_SIZE], int rows, int cols, Position start, Position goal, int vis[][MAX_SIZE]) { 
    auto startTime = chrono::steady_clock::now();
    Result result;
    int distance[MAX_SIZE][MAX_SIZE];

    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            distance[i][j] = INF;
        }
    }

    priority_queue<AStarNode> pq;
    int deltaRow[] = {-1, 1, 0, 0};
    int deltaCol[] = {0, 0, -1, 1};
    distance[start.row][start.col] = 0;
    pq.push({start.row, start.col, 0, manhattan(start.row, start.col, goal)});
    result.nodesDiscovered++;
    if (vis) vis[start.row][start.col] = DISCOVERED;

    while(!pq.empty()){
        AStarNode current = pq.top();
        pq.pop();

        if(current.cost > distance[current.row][current.col]){
            continue;
        }
        result.nodesVisited++;
        if (vis) vis[current.row][current.col] = VISITED;

        if(current.row == goal.row && current.col == goal.col){
            result.pathFound = true;
            result.pathLength = current.cost;
            break;
        }

        for(int i = 0; i < 4; i++){
            int newRow = current.row + deltaRow[i];
            int newCol = current.col + deltaCol[i];

            if (newRow < 0 || newRow >= rows || newCol < 0 || newCol >= cols) {
                continue; 
            }
            if(grid[newRow][newCol] == 1) {
                continue;
            }

            int newCost = current.cost + 1;
            if(newCost < distance[newRow][newCol]){
                if (distance[newRow][newCol] == INF) {
                    result.nodesDiscovered++;
                    if (vis) vis[newRow][newCol] = DISCOVERED;
                }
                distance[newRow][newCol] = newCost;
                int newHeuristic = manhattan(newRow, newCol, goal);
                pq.push({newRow, newCol, newCost, newHeuristic});
            }
        }
    }
    
    auto endTime = chrono::steady_clock::now();
    result.executionTime = chrono::duration<double, std::micro>(endTime - startTime).count();
    return result;
}