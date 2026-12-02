#include "grid.h"
#include <cstdlib>

void generateGrid(int grid[][MAX_SIZE], int rows, int cols, double density, Position start, Position goal) {
    for(int i = 0; i < rows; i++) {
        for(int j = 0; j < cols; j++) {
            grid[i][j] = 0;
        }
    }
    int totalObstacles = rows * cols * density;
    int obstaclesPlaced = 0;

    while(obstaclesPlaced < totalObstacles) {
        int randomRow = rand() % rows;
        int randomCol = rand() % cols;

        if((randomRow == start.row && randomCol == start.col) || (randomRow == goal.row && randomCol == goal.col)) {
            continue;
        }
        if(grid[randomRow][randomCol] == 1){
            continue;
        }
        grid[randomRow][randomCol] = 1;
        obstaclesPlaced++;
    }  
}

// check to make sure there exists a path between start and target by running bfs
bool generateValidGrid(int grid[][MAX_SIZE], int rows, int cols, double density, Position start, Position goal) {    
    const int MAX_ATTEMPTS = 1000;
    for(int i = 0; i < MAX_ATTEMPTS; i++) {
        generateGrid(grid, rows, cols, density, start, goal);
        Result result = bfs(grid, rows, cols, start, goal);
        if(result.pathFound) {
            return true; 
        }
    }
    return false; 
}