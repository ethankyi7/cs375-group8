#ifndef GRID_H
#define GRID_H

#include "algorithms.h"

void generateGrid(int grid[][MAX_SIZE], int rows, int cols, double density, Position start, Position goal);
bool generateValidGrid(int grid[][MAX_SIZE], int rows, int cols, double density, Position start, Position goal);

#endif