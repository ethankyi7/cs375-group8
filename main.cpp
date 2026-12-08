#include "algorithms.h"
#include "grid.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstdlib>
#include <string>

static void saveVis(const int vis[][MAX_SIZE], int size, const string& filename) {
    ofstream out(filename);
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++)
            out << vis[i][j] << (j + 1 < size ? "," : "");
        out << "\n";
    }
}

static void resetVis(const int grid[][MAX_SIZE], int vis[][MAX_SIZE], int size) {
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            vis[i][j] = grid[i][j];
}

int main(){
    srand(42); // Seed for reproducibility
    int sizes[] = {50, 100, 250, 500, 1000};
    int densities[] = {0, 5, 10, 15, 20, 25, 30, 35, 40};
    const int TRIALS = 30;
    const int VIS_MAX_SIZE = 100;   
    string names[] = {"BFS", "Dijkstra", "A*"};
    string fileNames[] = {"bfs", "dijkstra", "astar"};  
    static int grid[MAX_SIZE][MAX_SIZE];
    static int vis[MAX_SIZE][MAX_SIZE]; 
    ofstream resultsFile("results.csv");
    ofstream summaryFile("summary.csv");

    if(!resultsFile.is_open() || !summaryFile.is_open()) {
        cerr << "Error opening output files." << endl;
        return 1;
    }

    resultsFile << "GridSize,Density,Trial,Algorithm,Time_us,NodesVisited,NodesDiscovered,PathLength,PathFound\n";
    summaryFile << "GridSize,Density,Algorithm,SuccessfulTrials,AvgTime_us,AvgNodesVisited,AvgNodesDiscovered,AvgPathLength\n";
    cout << fixed << setprecision(2);

    for(int s = 0; s < 5; s++){
        int size = sizes[s];
        Position start = {0, 0};
        Position goal = {size - 1, size - 1};

        for(int d = 0; d < 9; d++){
            double density = densities[d] / 100.0;
            double totalTime[3] = {0};
            double totalVisited[3] = {0};
            double totalDiscovered[3] = {0};
            double totalPathLength[3] = {0};
            int successfulTrials = 0;

            for(int t = 0; t < TRIALS; t++){
                if(!generateValidGrid(grid, size, size, density, start, goal)) {
                    cout << "Failed to generate a valid grid."  << endl;
                    continue;
                }

                Result results[3];
                results[0] = bfs(grid, size, size, start, goal);
                results[1] = dijkstra(grid, size, size, start, goal);
                results[2] = astar(grid, size, size, start, goal);

                const int VIS_SIZE = 1000;    
                const int VIS_DENSITY = 30; 
                // generate visual seperately so it doesn't interfere with runtime
                if (t == 0 && size == VIS_SIZE && densities[d] == VIS_DENSITY) {
                    for (int a = 0; a < 3; a++) {
                        resetVis(grid, vis, size);
                        if (a == 0)      bfs(grid, size, size, start, goal, vis);
                        else if (a == 1) dijkstra(grid, size, size, start, goal, vis);
                        else             astar(grid, size, size, start, goal, vis);

                        saveVis(vis, size, "vis_" + fileNames[a] + "_" + to_string(size) + "_" + to_string(densities[d]) + ".csv");
                    }
                }

                //verify algorithms work correctly, all should produce same path length and path found status
                if(!results[0].pathFound || !results[1].pathFound || !results[2].pathFound ||
                     results[0].pathLength != results[1].pathLength || results[1].pathLength != results[2].pathLength) {
                    cout << "ERROR: Algorithms produced different results" << endl;
                    cout << "Grid Size: " << size << ", Density: " << density << ", Trial: " << t+1 << endl;
                    return 1;
                }

                successfulTrials++;
                for(int a = 0; a < 3; a++){
                    totalTime[a] += results[a].executionTime;
                    totalVisited[a] += results[a].nodesVisited;
                    totalDiscovered[a] += results[a].nodesDiscovered;
                    totalPathLength[a] += results[a].pathLength;

                    resultsFile << size << "," 
                                << densities[d] << "," 
                                << t+1 << "," 
                                << names[a] << ","
                                << results[a].executionTime << "," 
                                << results[a].nodesVisited << ","
                                << results[a].nodesDiscovered << ","
                                << results[a].pathLength << ","
                                << results[a].pathFound << "\n";
                }
            }

            cout << "\n============================================================\n";
            cout << "Grid Size: " << size << "x" << size << endl;
            cout << "Obstacle Density: " << densities[d] << "%" << endl;
            cout << "Successful Trials: " << successfulTrials
            << "/" << TRIALS << endl;
            cout << "============================================================\n";

            if(successfulTrials == 0){
                cout << "No successful trials." << endl;
                continue;
            }
            
            cout << left
            << setw(12) << "Algorithm"
            << setw(16) << "Avg Time(us)"
            << setw(16) << "Avg Visited"
            << setw(16) << "Avg Discovered"
            << endl;

            for(int a = 0; a < 3; a++){
                double avgTime = totalTime[a] / successfulTrials;
                double avgVisited = totalVisited[a] / successfulTrials;
                double avgDiscovered = totalDiscovered[a] / successfulTrials;
                double avgPathLength = totalPathLength[a] / successfulTrials;

                cout << left
                    << setw(12) << names[a]
                    << setw(16) << avgTime
                    << setw(16) << avgVisited
                    << setw(16) << avgDiscovered
                    << endl;

                summaryFile << size << ","
                            << densities[d] << ","
                            << names[a] << ","
                            << successfulTrials << ","
                            << avgTime << ","
                            << avgVisited << ","
                            << avgDiscovered << ","
                            << avgPathLength << "\n";
            }
            cout << "\nAverage Path Length: "
                << totalPathLength[0] / successfulTrials << endl;

            cout << "============================================================\n";
        }
    }
    resultsFile.close();
    summaryFile.close();

    cout << "\nAll experiments completed." << endl;
    cout << "Raw results saved to results.csv" << endl;
    cout << "Average results saved to summary.csv" << endl;

    return 0;
}