main: main.cpp grid.cpp astar.cpp bfs.cpp dijkstras.cpp
	g++ -std=c++17 main.cpp grid.cpp astar.cpp bfs.cpp dijkstras.cpp -o main

clean:
	rm -f main