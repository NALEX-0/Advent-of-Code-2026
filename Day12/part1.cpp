/*
Complexity is very complex ask your favorite LLM, but if you still want an intuition its close to O(K M^2), 
where K: number of different room types and M: side length of a mundane room

Algorithm: Hierarchical Graph Compression + Dynamic Programming + Dijkstra
1. Read the input and store the recursive and mundane templates of each room type
2. For each mundane room:
    - Create a graph where each empty cell is a vertex
    - Connect adjacent empty cells with edges of weight 1
    - Identify the boundary doorways
    - Compress the graph
3. To compress a graph:
    - Remove non-boundary vertices with degree 0 or 1 recursively
    - Identify all connected components
    - Discard components with fewer than two boundary doorway incidences
    - For components with at most four boundary vertices, calculate their pairwise shortest distances using
      Dijkstra and replace them with weighted edges
    - For larger components, preserve boundary vertices and junctions
    - Contract chains of degree-2 non-boundary vertices into single edges with the sum of their weights
    - Remove parallel edges, keeping only the edge with the minimum weight
4. Store the compressed mundane graphs as the base case of the dynamic programming approach
5. For each recursive depth from 1 to 8:
    - For each room type:
        - Read its recursive template
        - Construct a graph by copying the compressed graphs of the child rooms from the previous depth
        - Connect matching doorways of adjacent child room s with edges of weight 1
        - Identify the external boundary doorways
        - Compress the resulting graph
        - Store it for the next recursive depth
6. Construct the final graph using room T's recursive template and the compressed graphs from depth 8
7. Identify all leftmost boundary vertices as sources and all rightmost boundary vertices as targets
8. Initialize multi-source Dijkstra:
    - Set the distance of every vertex to infinity
    - Set the distance of every source to 0
    - Insert all sources into the priority queue
9. Execute Dijkstra:
    - Extract the vertex with the minimum distance
    - Skip outdated priority queue entries
    - If the vertex is a target, return its distance
    - Otherwise, relax all adjacent edges
    - Repeat until a target is reached or the priority queue becomes empty
10. Print the minimum distance, or -1 if no valid path exists
*/

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <map>
#include <array>
#include <algorithm>
#include <functional>
#include <limits>
#include <stdexcept>
#include <utility>
#include <fstream>

using namespace std;

#define ll long long

const ll INF = numeric_limits<ll>::max() / 4;

const int U = 0, R = 1, D = 2, L = 3;

struct Room {
    vector<string> recursive;
    vector<string> mundane;
};

struct Edge {
    int u, v;
    ll w;
};

struct Port {
    int pos, id;
};

struct Graph {
    int size = 0;
    int n = 0;

    vector<Edge> edges;
    array<vector<Port>, 4> side;

    void addEdge(int u, int v, ll w) {
        if (u != v) {
            edges.push_back({u, v, w});
        }
    }
};

// Adjacency list representation
struct Adj {
    vector<int> head, next;
    vector<Edge>& e;

    Adj(Graph& g)
        : head(g.n, -1),
          next(2 * g.edges.size()),
          e(g.edges) {

        for (int i=0; i<(int)e.size(); i++) {
            int a = 2 * i;
            int b = a + 1;

            next[a] = head[e[i].u];
            head[e[i].u] = a;

            next[b] = head[e[i].v];
            head[e[i].v] = b;
        }
    }

    int to(int a) {
        return (a & 1) ? e[a / 2].u : e[a / 2].v;
    }
};

// Compress a graph while preserving boundary distances
Graph compress(Graph g) {
    Adj adj(g);

    vector<int> degree(g.n, 0);
    vector<int> ports(g.n, 0);
    vector<int> id(g.n, -1);

    vector<char> alive(g.edges.size(), 1);
    vector<char> seen(g.n, 0);
    vector<char> keep(g.n, 0);

    for (auto& e : g.edges) {
        degree[e.u]++;
        degree[e.v]++;
    }

    for (auto& side : g.side) {
        for (auto p : side) {
            ports[p.id]++;
        }
    }

    // Step 1: Remove interior dead ends
    queue<int> q;

    for (int u=0; u<g.n; u++) {
        if (!ports[u] && degree[u] <= 1) {
            q.push(u);
        }
    }

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int a=adj.head[u]; a!=-1; a=adj.next[a]) {
            if (!alive[a / 2]) {
                continue;
            }

            alive[a / 2] = 0;

            int v = adj.to(a);

            degree[u]--;
            degree[v]--;

            if (!ports[v] && degree[v] == 1) {
                q.push(v);
            }
        }
    }

    Graph out;
    out.size = g.size;

    vector<int> comp, terminals;
    vector<ll> dist(g.n, INF);

    // Step 2: Find connected components
    for (int s=0; s<g.n; s++) {
        if (seen[s] || (!degree[s] && !ports[s])) {
            continue;
        }

        comp.clear();
        terminals.clear();

        comp.push_back(s);
        seen[s] = 1;

        int count = 0;

        for (size_t i=0; i<comp.size(); i++) {
            int u = comp[i];

            count += ports[u];

            if (ports[u]) {
                terminals.push_back(u);
            }

            for (int a=adj.head[u]; a!=-1; a=adj.next[a]) {
                if (!alive[a / 2]) {
                    continue;
                }

                int v = adj.to(a);

                if (!seen[v]) {
                    seen[v] = 1;
                    comp.push_back(v);
                }
            }
        }

        // Discard components that cannot connect
        // different boundary incidences
        if (count < 2) {
            continue;
        }

        // Step 3: Compress small components
        if (terminals.size() <= 4) {
            for (int u : terminals) {
                id[u] = out.n++;
            }

            for (size_t i=0; i+1<terminals.size(); i++) {
                for (int u : comp) {
                    dist[u] = INF;
                }

                priority_queue<
                    pair<ll, int>,
                    vector<pair<ll, int>>,
                    greater<pair<ll, int>>
                > pq;

                int src = terminals[i];

                dist[src] = 0;
                pq.push({0, src});

                while (!pq.empty()) {
                    auto [d, u] = pq.top();
                    pq.pop();

                    if (d != dist[u]) {
                        continue;
                    }

                    for (int a=adj.head[u]; a!=-1; a=adj.next[a]) {
                        if (!alive[a / 2]) {
                            continue;
                        }

                        int v = adj.to(a);
                        ll nd = d + g.edges[a / 2].w;

                        if (nd < dist[v]) {
                            dist[v] = nd;
                            pq.push({nd, v});
                        }
                    }
                }

                for (size_t j=i+1; j<terminals.size(); j++) {
                    out.addEdge(
                        id[src],
                        id[terminals[j]],
                        dist[terminals[j]]
                    );
                }
            }
        } else {
            // Preserve larger components as sparse graphs
            for (int u : comp) {
                keep[u] = 1;
            }
        }
    }

    // Step 4: Preserve boundary vertices and junctions
    for (int u=0; u<g.n; u++) {
        if (keep[u] && (ports[u] || degree[u] != 2)) {
            id[u] = out.n++;
        }
    }

    // Step 5: Contract degree-two chains
    for (int u=0; u<g.n; u++) {
        if (!keep[u] || id[u] < 0) {
            continue;
        }

        for (int a=adj.head[u]; a!=-1; a=adj.next[a]) {
            if (!alive[a / 2]) {
                continue;
            }

            int v = adj.to(a);
            ll w = g.edges[a / 2].w;

            alive[a / 2] = 0;

            while (id[v] < 0) {
                int b = adj.head[v];

                while (b != -1 && !alive[b / 2]) {
                    b = adj.next[b];
                }

                if (b == -1) {
                    throw logic_error("Broken chain");
                }

                w += g.edges[b / 2].w;
                alive[b / 2] = 0;

                v = adj.to(b);
            }

            out.addEdge(id[u], id[v], w);
        }
    }

    // Step 6: Remove redundant parallel edges
    for (auto& e : out.edges) {
        if (e.u > e.v) {
            swap(e.u, e.v);
        }
    }

    sort(
        out.edges.begin(),
        out.edges.end(),
        [](Edge a, Edge b) {
            if (a.u != b.u) {
                return a.u < b.u;
            }

            if (a.v != b.v) {
                return a.v < b.v;
            }

            return a.w < b.w;
        }
    );

    out.edges.erase(
        unique(
            out.edges.begin(),
            out.edges.end(),
            [](Edge a, Edge b) {
                return a.u == b.u && a.v == b.v;
            }
        ),
        out.edges.end()
    );

    // Preserve remaining boundary doorways
    for (int s=0; s<4; s++) {
        for (auto p : g.side[s]) {
            if (id[p.id] >= 0) {
                out.side[s].push_back({
                    p.pos,
                    id[p.id]
                });
            }
        }
    }

    return out;
}

// Build a graph from a mundane room
Graph buildMundane(vector<string>& grid) {
    Graph g;

    int n = grid.size();

    g.size = n;

    vector<vector<int>> id(n, vector<int>(n, -1));

    // Create a vertex for each empty cell
    for (int r=0; r<n; r++) {
        for (int c=0; c<n; c++) {
            if (grid[r][c] == '.') {
                id[r][c] = g.n++;
            }
        }
    }

    // Connect adjacent empty cells
    for (int r=0; r<n; r++) {
        for (int c=0; c<n; c++) {
            int u = id[r][c];

            if (u < 0) {
                continue;
            }

            if (r + 1 < n && id[r + 1][c] >= 0) {
                g.addEdge(u, id[r + 1][c], 1);
            }

            if (c + 1 < n && id[r][c + 1] >= 0) {
                g.addEdge(u, id[r][c + 1], 1);
            }

            // Identify boundary doorways
            if (r == 0) {
                g.side[U].push_back({c, u});
            }

            if (c == n - 1) {
                g.side[R].push_back({r, u});
            }

            if (r == n - 1) {
                g.side[D].push_back({c, u});
            }

            if (c == 0) {
                g.side[L].push_back({r, u});
            }
        }
    }

    return compress(std::move(g));
}

// Construct a recursive room using compressed child graphs
Graph compose(vector<string>& layout, map<char, Graph>& prev) {
    Graph g;

    int n = layout.size();
    int m = prev.at(layout[0][0]).size;

    g.size = n * m;

    vector<vector<int>> base(n, vector<int>(n));

    // Copy compressed child graphs
    for (int r=0; r<n; r++) {
        for (int c=0; c<n; c++) {
            Graph& ch = prev.at(layout[r][c]);

            int b = base[r][c] = g.n;

            g.n += ch.n;

            for (auto e : ch.edges) {
                g.addEdge(
                    b + e.u,
                    b + e.v,
                    e.w
                );
            }

            auto append = [&](int side, int offset) {
                for (auto p : ch.side[side]) {
                    g.side[side].push_back({
                        offset + p.pos,
                        b + p.id
                    });
                }
            };

            if (r == 0) {
                append(U, c * m);
            }

            if (c == n - 1) {
                append(R, r * m);
            }

            if (r == n - 1) {
                append(D, c * m);
            }

            if (c == 0) {
                append(L, r * m);
            }
        }
    }

    // Connect matching doorways using two pointers
    auto connect = [&](
        vector<Port>& a,
        int ba,
        vector<Port>& b,
        int bb
    ) {
        size_t i = 0;
        size_t j = 0;

        while (i < a.size() && j < b.size()) {
            if (a[i].pos < b[j].pos) {
                i++;
            } else if (a[i].pos > b[j].pos) {
                j++;
            } else {
                g.addEdge(
                    ba + a[i].id,
                    bb + b[j].id,
                    1
                );

                i++;
                j++;
            }
        }
    };

    // Connect adjacent child rooms
    for (int r=0; r<n; r++) {
        for (int c=0; c<n; c++) {
            Graph& ch = prev.at(layout[r][c]);

            if (c + 1 < n) {
                connect(
                    ch.side[R],
                    base[r][c],
                    prev.at(layout[r][c + 1]).side[L],
                    base[r][c + 1]
                );
            }

            if (r + 1 < n) {
                connect(
                    ch.side[D],
                    base[r][c],
                    prev.at(layout[r + 1][c]).side[U],
                    base[r + 1][c]
                );
            }
        }
    }

    return g;
}

// Multi-source Dijkstra
ll shortest(Graph& g) {
    Adj adj(g);

    vector<ll> dist(g.n, INF);
    vector<char> target(g.n, 0);

    priority_queue<
        pair<ll, int>,
        vector<pair<ll, int>>,
        greater<pair<ll, int>>
    > pq;

    // Rightmost doorways are targets
    for (auto p : g.side[R]) {
        target[p.id] = 1;
    }

    // Leftmost doorways are sources
    for (auto p : g.side[L]) {
        if (dist[p.id] != 0) {
            dist[p.id] = 0;
            pq.push({0, p.id});
        }
    }

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d != dist[u]) {
            continue;
        }

        // First extracted target is optimal
        if (target[u]) {
            return d;
        }

        for (int a=adj.head[u]; a!=-1; a=adj.next[a]) {
            int v = adj.to(a);

            ll nd = d + g.edges[a / 2].w;

            if (nd < dist[v]) {
                dist[v] = nd;
                pq.push({nd, v});
            }
        }
    }

    return -1;
}

int main(int argc, char** argv) {
    ifstream file("input.txt");
    string line;
    
    map<char, Room> rooms;
    char current = '\0';
    
    while (getline(file, line)) {
        if (line.empty()) {
            continue;
        }
    
        if (line.rfind("Room", 0) == 0) {
            current = line.at(line.find('"') + 1);
            continue;
        }

        if (line.find_first_not_of("#.") == string::npos) {
            rooms[current].mundane.push_back(line);
        } 
        else {
            rooms[current].recursive.push_back(line);
        }
    }

    int EXPANSIONS = argc > 1 ? stoi(argv[1]) : 8;

    map<char, Graph> dp;

    // Base case: mundane rooms
    for (auto& [type, room] : rooms) {
        dp[type] = buildMundane(room.mundane);
    }

    // Bottom-up dynamic programming
    for (int d=1; d<=EXPANSIONS; d++) {
        map<char, Graph> next;

        for (auto& [type, room] : rooms) {
            next[type] = compress(
                compose(room.recursive, dp)
            );
        }

        dp = std::move(next);
    }

    // Initial recursive deployment of room T
    Graph finalGraph = compose(rooms.at('T').recursive, dp);

    cout << shortest(finalGraph) << endl;
}