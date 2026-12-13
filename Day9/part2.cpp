/*
Complexity O(N * M)

Algorithm: Constraint Propagation Using a Queue
1. Read the grid
2. Initialize a queue containing all damaged tiles ('.')
3. While the queue is not empty:
    3.1 Pop a tile (r, c)
    3.2 If the tile is already repaired, skip it
    3.3 Initialize two sets: required and possible
    3.4 Examine its four neighboring tiles:
        3.4.1 If the neighbor is outside the grid or is '#', ignore that direction
        3.4.2 If the neighbor is damaged ('.'), add the direction to possible
        3.4.3 If the neighbor is a known trace that connects towards the current tile, add the direction
              to both required and possible
        3.4.4 Else ignore that direction
    3.5 If required contains exactly two directions:
        then repair the tile using these directions
    3.6 Else if possible contains exactly two directions:
        then repair the tile using these directions
    3.7 Else:
        then leave the tile damaged and continue
    3.8 Push all damaged neighbors of the repaired tile into the queue
4. Initialize totalTime = 0
5. Iterate over every tile (r, c) in the grid:
    5.1 Skip obstructions ('#') and damaged traces ('.')
    5.2 Calculate positionFactor = 1 + r + 1000 * c
    5.3 Calculate tileTime = baseTime[tile] * positionFactor
    5.4 Add tileTime to totalTime
6. Return totalTime
*/

#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <string>
#include <numeric>
#include <fstream>

using namespace std;

const int UNKNOWN   = -1;
const int FORBIDDEN = 0;
const int REQUIRED  = 1;

const int UP    = 1;
const int RIGHT = 2;
const int DOWN  = 4;
const int LEFT  = 8;

const int dr[] = {-1, 0, 1, 0};
const int dc[] = {0, 1, 0, -1};
const int dir[] = {UP, RIGHT, DOWN, LEFT};

const map<char, int> masks = {
    {'|', UP | DOWN},
    {'-', LEFT | RIGHT},
    {'F', DOWN | RIGHT},
    {'7', DOWN | LEFT},
    {'L', UP | RIGHT},
    {'J', UP | LEFT}
};

const map<int, char> shapes = {
    {UP | DOWN, '|'},
    {LEFT | RIGHT, '-'},
    {DOWN | RIGHT, 'F'},
    {DOWN | LEFT, '7'},
    {UP | RIGHT, 'L'},
    {UP | LEFT, 'J'}
};

const map<char, int> printTime = {
    {'|', 2},
    {'-', 3},
    {'F', 5},
    {'7', 7},
    {'L', 11},
    {'J', 13}
};

// Disjoint Set Union
struct DSU {
    vector<int> parent, sz;
    int components;

    DSU(int n) : parent(n), sz(n, 1), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) {
        if (parent[x] == x) {
            return x;
        }
        return parent[x] = find(parent[x]);
    }

    int size(int x) {
        return sz[find(x)];
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            return;
        }
        if (sz[a] < sz[b]) {
            swap(a, b);
        }

        parent[b] = a;
        sz[a] += sz[b];
        components--;
    }
};

struct Edge {
    int u, v;
};

// State of the current search branch.
struct State {
    vector<int> edges;
    vector<int> degree;
    vector<int> unknown;
    DSU dsu;

    State(int vertices, int edgeCount)
        : edges(edgeCount, UNKNOWN),
          degree(vertices, 0),
          unknown(vertices, 0),
          dsu(vertices) {}
};

class Solver {
private:
    vector<string> grid;
    int n, m, V;
    vector<vector<int>> id;
    vector<pair<int, int>> positions;
    vector<Edge> edges;

    // adj[u][d] = edge ID in direction d.
    // -1 means no edge exists.
    vector<array<int, 4>> adj;

    bool inside(int r, int c) {
        return r >= 0 && r < n && c >= 0 && c < m;
    }

    // Construct the graph.
    void buildGraph() {
        id.assign(n, vector<int>(m, -1));
        V = 0;
        for (int r=0; r<n; r++) {
            for (int c=0; c<m; c++) {
                if (grid[r][c] != '#') {
                    id[r][c] = V++;
                    positions.push_back({r, c});
                }
            }
        }

        adj.assign(V, {-1, -1, -1, -1});
        for (int u=0; u<V; u++) {
            auto [r, c] = positions[u];
            for (int d : {1, 2}) {
                int nr = r + dr[d];
                int nc = c + dc[d];

                if (!inside(nr, nc)) {
                    continue;
                }

                int v = id[nr][nc];
                if (v == -1) {
                    continue;
                }

                int e = edges.size();
                edges.push_back({u, v});

                adj[u][d] = e;
                adj[v][(d + 2) % 4] = e;
            }
        }
    }

    bool setEdge(State& s, int e, int value) {
        if (s.edges[e] != UNKNOWN) {
            return s.edges[e] == value;
        }

        auto [u, v] = edges[e];
        if (value == REQUIRED) {
            // Cannot exceed degree two
            if (s.degree[u] == 2 || s.degree[v] == 2)
                return false;

            int ru = s.dsu.find(u);
            int rv = s.dsu.find(v);

            // Reject premature cycles
            if (ru == rv) {
                if (s.dsu.size(u) != V) {
                    return false;
                }
            } 
            else {
                s.dsu.unite(u, v);
            }

            s.degree[u]++;
            s.degree[v]++;
        }

        s.edges[e] = value;

        s.unknown[u]--;
        s.unknown[v]--;

        return true;
    }

    bool initialize(State& s) {
        for (int u=0; u<V; u++) {
            for (int e : adj[u]) {
                if (e != -1) {
                    s.unknown[u]++;
                }
            }
        }

        for (int u=0; u<V; u++) {
            auto [r, c] = positions[u];
            char tile = grid[r][c];

            if (tile == '.') {
                continue;
            }

            int mask = masks.at(tile);
            for (int d=0; d<4; d++) {
                int e = adj[u][d];
                bool connected = mask & dir[d];

                if (e == -1) {
                    if (connected) {
                        return false;
                    }
                    continue;
                }

                int value = connected ? REQUIRED : FORBIDDEN;
                if (!setEdge(s, e, value)) {
                    return false;
                }
            }
        }

        return true;
    }

    bool propagate(State& s) {
        bool changed = true;

        while (changed) {
            changed = false;

            for (int u=0; u<V; u++) {
                int degree = s.degree[u];
                int unknown = s.unknown[u];

                if (degree > 2) {
                    return false;
                }

                if (degree + unknown < 2) {
                    return false;
                }

                if (unknown == 0) {
                    continue;
                }

                int value;
                if (degree == 2) {
                    value = FORBIDDEN;
                } 
                else if (degree + unknown == 2) {
                    value = REQUIRED;
                } 
                else {
                    continue;
                }

                for (int e : adj[u]) {
                    if (e == -1) {
                        continue;
                    }

                    if (s.edges[e] != UNKNOWN) {
                        
                        continue;
                    }

                    if (!setEdge(s, e, value)) {
                        return false;
                    }
                    changed = true;
                }
            }

            for (int e=0; e<(int)edges.size(); e++) {
                if (s.edges[e] != UNKNOWN) {
                    continue;
                }

                auto [u, v] = edges[e];
                if (s.dsu.find(u) == s.dsu.find(v) && s.dsu.size(u) < V) {
                    if (!setEdge(s, e, FORBIDDEN)) {
                        return false;
                    }
                    changed = true;
                }
            }
        }
        return true;
    }

    bool canConnect(const State& s) {
        if (V == 0) {
            return false;
        }

        vector<bool> visited(V, false);
        queue<int> q;

        q.push(0);
        visited[0] = true;

        int count = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();

            count++;
            for (int e : adj[u]) {
                if (e == -1 || s.edges[e] == FORBIDDEN) {
                    continue;
                }

                auto [a, b] = edges[e];
                int v = (a == u ? b : a);
                if (!visited[v]) {
                    visited[v] = true;
                    q.push(v);
                }
            }
        }

        return count == V;
    }

    int chooseEdge(const State& s) {
        int bestEdge = -1;
        int bestCount = INT_MAX;

        for (int u=0; u<V; u++) {
            if (s.unknown[u] == 0) {
                continue;
            }

            if (s.unknown[u] >= bestCount) {
                continue;
            }

            for (int e : adj[u]) {
                if (e != -1 && s.edges[e] == UNKNOWN) {
                    bestEdge = e;
                    bestCount = s.unknown[u];

                    break;
                }
            }
        }

        return bestEdge;
    }

    // Recursive backtracking
    bool dfs(State& s) {
        if (!propagate(s)) {
            return false;
        }

        if (!canConnect(s)) {
            return false;
        }

        int e = chooseEdge(s);
        if (e == -1) {
            if (s.dsu.components != 1) {
                return false;
            }

            for (int degree : s.degree) {
                if (degree != 2) {
                    return false;
                }
            }
            return true;
        }

        for (int value : {REQUIRED, FORBIDDEN}) {
            State next = s;
            if (!setEdge(next, e, value)) {
                continue;
            }
            if (dfs(next)) {
                s = move(next);
                return true;
            }
        }
        return false;
    }

    void reconstruct(const State& s) {
        for (int u=0; u<V; u++) {
            int mask = 0;
            for (int d=0; d<4; d++) {
                int e = adj[u][d];
                if (e != -1 && s.edges[e] == REQUIRED) {
                    mask |= dir[d];
                }
            }
            auto [r, c] = positions[u];
            grid[r][c] = shapes.at(mask);
        }
    }

    long long calculateTime() {
        long long ans = 0;
        for (int r=0; r<n; r++) {
            for (int c=0; c<m; c++) {
                char tile = grid[r][c];
                if (tile == '#') {
                    continue;
                }

                long long factor = 1LL + r + 1000LL * c;
                ans += printTime.at(tile) * factor;
            }
        }
        return ans;
    }

public:
    Solver(vector<string> input) : grid(move(input)) {
        n = grid.size();
        m = n ? grid[0].size() : 0;
    }

    long long solve() {
        buildGraph();
        if (V == 0) {
            return -1;
        }
        State s(V, edges.size());

        if (!initialize(s)) {
            return -1;
        }

        if (!dfs(s)) {
            return -1;
        }

        reconstruct(s);

        // for (const string& row : grid)
        //     cout << row << endl;

        return calculateTime();
    }
};

int main() {
    ifstream file("input.txt");
    string line;

    vector<string> grid;
    while (getline(file, line)) {
        grid.push_back(line);
    }

    Solver solver(grid);

    cout << solver.solve() << endl;;
}