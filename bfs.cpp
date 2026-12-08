#include "algorithms.h"
#include <queue>

Result bfs(int grid[][MAX_SIZE], int rows, int cols, Position start, Position goal,
           int vis[][MAX_SIZE]) {  
    auto startTime = chrono::steady_clock::now();
    Result result;
    int distance[MAX_SIZE][MAX_SIZE];

    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){
            distance[i][j] = -1;
        }
    }

    queue<Position> q;
    int deltaRow[] = {-1, 1, 0, 0};
    int deltaCol[] = {0, 0, -1, 1};

    distance[start.row][start.col] = 0;
    q.push(start);
    result.nodesDiscovered++;
    if (vis) vis[start.row][start.col] = DISCOVERED;

    while(!q.empty()){
        Position current = q.front();
        q.pop();
        result.nodesVisited++;
        if (vis) vis[current.row][current.col] = VISITED;

        if(current.row == goal.row && current.col == goal.col){
            result.pathFound = true;
            result.pathLength = distance[current.row][current.col];
            break;
        }

        for(int i = 0; i < 4; i++){
            int newRow = current.row + deltaRow[i];
            int newCol = current.col + deltaCol[i];

            if (newRow < 0 || newRow >= rows || newCol < 0 || newCol >= cols) {
                continue;
            }
            if(grid[newRow][newCol] == 1 || distance[newRow][newCol] != -1) {
                continue;
            }

            distance[newRow][newCol] = distance[current.row][current.col] + 1;
            q.push({newRow, newCol});
            result.nodesDiscovered++;
            if (vis) vis[newRow][newCol] = DISCOVERED;
        }
    }
    auto endTime = chrono::steady_clock::now();
    result.executionTime = chrono::duration<double, std::micro>(endTime - startTime).count();
    return result;
}