/*
Complexity O(NM + TK(log(K+1) + (T+1))), K: number of robots, V: number of traversable cells and T: number of states explored by A*

Algorithm: A*
1. Split the input into regions using blank lines
2. Initialize answer = 1
3. For each region:
    3.1 Find all robots and shelters
    3.2 Perform multi-source BFS starting from all shelters:
        3.2.1 Calculate the minimum distance from every cell to its nearest shelter
        3.2.2 Store these distances in a vector
    3.3 Define the heuristic of a state:
        3.3.1 Find the distance of each robot to its nearest shelter
        3.3.2 Return the maximum of these distances
    3.4 Initialize a priority queue
    3.5. Initialize a map storing the best distance for each state
    3.6 Insert the initial state with:
        - g = 0
        - f = g + heuristic(state)
    3.7 While the priority queue is not empty:
        3.7.1 Extract the state with the smallest f
        3.7.2 Skip the state if a better path has already been found
        3.7.3 If all robots are in shelters return g
        3.7.4 For each of the four directions:
            - Move all robots according to the instruction
            - Sort the resulting state
            - Calculate newG = g + 1
            - If the state is new or newG is better:
                - Update its distance in the map
                - Calculate newF = newG + heuristic(newState)
                - Insert the new state into the priority queue
    3.8 Multiply result by the minimum instructions
4. Print result
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <set>
#include <map>
#include <algorithm>
#include <utility>
#include <functional>
#include <fstream>

using namespace std;


#define Node pair<int, pair<int, vector<int>>>

vector<int> dr = {-1, 1, 0, 0};
vector<int> dc = {0, 0, -1, 1};


// Calculate distances to the nearest shelter
vector<int> calculateDistances(vector<string>& grid) {
    int n = grid.size();
    int m = grid[0].size();

    vector<int> dist(n * m, -1);
    queue<int> q;

    // Multi-source BFS initialization
    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            if (grid[i][j] == 'S') {
                int p = i * m + j;

                dist[p] = 0;
                q.push(p);
            }
        }
    }

    while (!q.empty()) {
        int p = q.front();
        q.pop();

        int r = p / m;
        int c = p % m;

        for (int d=0; d<4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (nr < 0 || nr >= n || nc < 0 || nc >= m) {
                continue;
            }

            if (grid[nr][nc] == '#') {
                continue;
            }

            int np = nr * m + nc;

            if (dist[np] != -1) {
                continue;
            }

            dist[np] = dist[p] + 1;
            q.push(np);
        }
    }

    return dist;
}


// Calculate the heuristic of a state
int heuristic(vector<int>& state, vector<int>& dist) {
    int h = 0;

    for (int p : state) {
        h = max(h, dist[p]);
    }

    return h;
}


// Broadcast an instruction
vector<int> moveRobots(
    vector<int>& state,
    vector<string>& grid,
    int d
) {
    int n = grid.size();
    int m = grid[0].size();

    vector<int> next = state;
    set<int> occupied(state.begin(), state.end());

    if (d == 1 || d == 3) {
        reverse(next.begin(), next.end());
    }

    for (int i=0; i<next.size(); i++) {
        int p = next[i];

        int r = p / m;
        int c = p % m;

        int nr = r + dr[d];
        int nc = c + dc[d];

        if (nr < 0 || nr >= n || nc < 0 || nc >= m) {
            continue;
        }

        if (grid[nr][nc] == '#') {
            continue;
        }

        int np = nr * m + nc;

        if (occupied.count(np)) {
            continue;
        }

        occupied.erase(p);
        occupied.insert(np);

        next[i] = np;
    }

    sort(next.begin(), next.end());

    return next;
}


// Solve a region using A*
int solveRegion(vector<string>& grid) {
    int n = grid.size();
    int m = grid[0].size();

    vector<int> robots;

    for (int i=0; i<n; i++) {
        for (int j=0; j<m; j++) {
            if (grid[i][j] == '@') {
                robots.push_back(i * m + j);
            }
        }
    }

    vector<int> dist = calculateDistances(grid);

    for (int p : robots) {
        if (dist[p] == -1) {
            return -1;
        }
    }

    // Node = {f, {-g, state}}
    priority_queue<Node, vector<Node>, greater<Node>> pq;

    map<vector<int>, int> best;

    best[robots] = 0;

    pq.push({
        heuristic(robots, dist),
        {0, robots}
    });

    while (!pq.empty()) {
        int g = -pq.top().second.first;
        vector<int> state = pq.top().second.second;

        pq.pop();

        // Ignore outdated entries
        if (g != best[state]) {
            continue;
        }

        // All robots are in shelters
        if (heuristic(state, dist) == 0) {
            return g;
        }

        for (int d=0; d<4; d++) {
            vector<int> next = moveRobots(state, grid, d);

            int newG = g + 1;

            if (best.count(next) && best[next] <= newG) {
                continue;
            }

            best[next] = newG;

            int newF = newG + heuristic(next, dist);

            pq.push({
                newF,
                {-newG, next}
            });
        }
    }
}


int main() {
    ifstream file("input.txt");
    string line;

    vector<string> grid;
    long long res = 1;

    while (getline(file, line)) {
        if (line.empty()) {
            if (!grid.empty()) {
                int result = solveRegion(grid);

                cout << "Region result: " << result << endl;

                res *= result;
                grid.clear();
            }
        } 
        else {
            grid.push_back(line);
        }
    }

    if (!grid.empty()) {
        int result = solveRegion(grid);

        cout << "Region result: " << result << endl;

        res *= result;
    }

    cout << res << endl;
}