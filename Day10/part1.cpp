/*
Complexity O(N * M), N: number of rows and M: number of columns

Algorithm: BFS + Minimum-cost maximum flow
1. Read the input and split it into regions
2. Initialize result = 1
3. For each region:
    3.1 Identify all robots and shelters
    3.2 Construct a flow graph:
    3.3 Create a vertex for every non crystal cell
    3.4 Create a super source and a super sink
    3.5 For every robot:
        - Connect the source to its cell
        - Set capacity = 1 and cost = 0
    3.6 For every shelter:
        - Connect its cell to the sink
        - Set capacity = 1 and cost = 0
    3.7 For every traversable cell:
        - Connect it to every traversable adjacent cell
        - Set capacity = number of robots and cost = 1
    3.8 Run minimum-cost maximum flow:
        - Find the shortest augmenting path in the residual graph
        - Augment the flow by one unit
        - Add the path cost to the total cost
        - Repeat until all robots have been assigned a shelter
    3.9 Multiply result by the minimum cost of the region
4. Return result
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
#include <utility>
#include <fstream>

using namespace std;


const long long INF = LLONG_MAX / 4;

struct Edge {
    int to, rev, cap, cost;
};

class MinCostFlow {
private:
    int n;
    vector<vector<Edge>> graph;

public:
    MinCostFlow(int n) : n(n), graph(n) {}

    void addEdge(int u, int v, int cap, int cost) {
        graph[u].push_back({
            v, (int)graph[v].size(), cap, cost
        });

        graph[v].push_back({
            u, (int)graph[u].size() - 1, 0, -cost
        });
    }

    pair<int, long long> solve(int source, int sink, int required) {
        int flow = 0;
        long long cost = 0;

        vector<long long> potential(n, 0);

        while (flow < required) {
            vector<long long> dist(n, INF);
            vector<int> parent(n, -1);
            vector<int> parentEdge(n, -1);

            priority_queue<
                pair<long long, int>,
                vector<pair<long long, int>>,
                greater<pair<long long, int>>
            > pq;

            dist[source] = 0;
            pq.push({0, source});

            // Dijkstra with reduced edge costs
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();

                if (d != dist[u]) {
                    continue;
                }

                for (int i=0; i<graph[u].size(); i++) {
                    Edge &e = graph[u][i];

                    if (e.cap == 0) {
                        continue;
                    }

                    long long newDist = d + e.cost + potential[u] - potential[e.to];

                    if (newDist < dist[e.to]) {
                        dist[e.to] = newDist;
                        parent[e.to] = u;
                        parentEdge[e.to] = i;

                        pq.push({newDist, e.to});
                    }
                }
            }

            // No augmenting path exists
            if (dist[sink] == INF) {
                break;
            }

            // Update potentials
            for (int i=0; i<n; i++) {
                if (dist[i] != INF) {
                    potential[i] += dist[i];
                }
            }

            // Augment one unit of flow
            for (int v=sink; v!=source; v=parent[v]) {
                int u = parent[v];
                Edge &e = graph[u][parentEdge[v]];
                cost += e.cost;
                e.cap--;
                graph[v][e.rev].cap++;
            }
            flow++;
        }
        return {flow, cost};
    }
};

long long solveRegion(vector<string>& grid) {
    int n = grid.size();
    int m = grid[0].size();

    int source = n * m;
    int sink = n * m + 1;

    MinCostFlow mcf(n * m + 2);

    int robots = 0;

    for (string& row : grid)
        robots += count(row.begin(), row.end(), '@');

    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};

    auto id = [&](int r, int c) {
        return r * m + c;
    };

    for (int r=0; r<n; r++) {
        for (int c=0; c<m; c++) {
            if (grid[r][c] == '#') {
                continue;
            }

            int u = id(r, c);

            // Connect robots to source
            if (grid[r][c] == '@') {
                mcf.addEdge(source, u, 1, 0);   
            }

            // Connect shelters to sink
            if (grid[r][c] == 'S') {
                mcf.addEdge(u, sink, 1, 0);
            }

            // Connect adjacent traversable cells
            for (int d=0; d<4; d++) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                if (nr < 0 || nr >= n || nc < 0 || nc >= m) {
                    continue;
                }
                if (grid[nr][nc] == '#') {
                    continue;
                }

                mcf.addEdge(u, id(nr, nc), robots, 1);
            }
        }
    }

    auto [flow, cost] = mcf.solve(source, sink, robots);

    return cost;
}

int main() {
    ifstream file("input.txt");
    string line;

    vector<string> grid;
    long long res = 1;

    while (getline(file, line)) {
        if (line.empty()) {
            if (!grid.empty()) {
                res *= solveRegion(grid);
                grid.clear();
            }
        } 
        else {
            grid.push_back(line);
        }
    }

    // Process the last region
    if (!grid.empty())
        res *= solveRegion(grid);

    cout << res << endl;

}