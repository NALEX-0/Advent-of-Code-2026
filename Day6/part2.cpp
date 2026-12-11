/*
Complexity O(V), since every vertex has at most four neighbors O(n^2)

Algorithm:
1. Construct an undirected graph using an adjacency list (vector<set<int>>)
2. Identify the four corner vertices (degree equal to 2)
3. Select an arbitrary corner A and perform BFS to calculate its distance to every vertex (distA)
4. Select the closest other corner B to A and perform a second BFS to calculate its distances (distB)
5. Calculate the grid's side length in edges L = distA[B]
6. Calculate the relative coordinates of every vertex v:
    x[v] = (distA[v] - distB[v] + L) / 2
    y[v] = (distA[v] + distB[v] - L) / 2
7. Iterate through all eight possible grid orientations by swapping and reversing the coordinate axes
8. For each orientation, calculate the translation required to position light 1 at (47, 30)
9. Verify that lights 2 and 3 match their expected coordinates (29, 59) and (56, 35)
10. Apply the valid transformation and translation to light 2026 and return its coordinates.
*/

#include <iostream>
#include <vector>
#include <set>
#include <queue>
#include <sstream>
#include <string>
#include <algorithm>
#include <utility>
#include <fstream>

using namespace std;

vector<set<int>> graph(10000);

vector<int> bfs(int start) {
    vector<int> dist(graph.size(), -1);
    queue<int> q;

    q.push(start);
    dist[start] = 0;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        for (int v : graph[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }

    return dist;
}

int main() {
    ifstream file("input.txt");
    string line;

    while (getline(file, line)) {
        int pos = line.find('-');
        int u = stoi(line.substr(0, pos));

        stringstream ss(line.substr(pos + 1));
        string token;
        while (getline(ss, token, ',')) {
            int v = stoi(token);
            graph[u].insert(v);
            graph[v].insert(u);
        }
    }

    vector<int> corners;

    for (int i=1; i<graph.size(); i++) {
        if (graph[i].size() == 2)
            corners.push_back(i);
    }

    int A = corners[0];
    vector<int> distA = bfs(A);

    // Find an adjacent corner
    int B = corners[1];
    for (int c : corners) {
        if (c != A && distA[c] < distA[B])
            B = c;
    }

    vector<int> distB = bfs(B);

    int L = distA[B];

    // Calculate relative coordinates
    vector<pair<int, int>> coords(graph.size());
    for (int i=1; i<graph.size(); i++) {
        int x = (distA[i] - distB[i] + L) / 2;
        int y = (distA[i] + distB[i] - L) / 2;
        coords[i] = {x, y};
    }

    // Expected coordinates
    pair<int, int> p1 = {47, 30};
    pair<int, int> p2 = {29, 59};
    pair<int, int> p3 = {56, 35};

    // Try all 8 orientations
    for (int sw=0; sw<=1; sw++) {
        for (int sx : {-1, 1}) {

            for (int sy : {-1, 1}) {
                auto transform = [&](int id) {
                    auto [x, y] = coords[id];
                    if (sw) {
                        swap(x, y);
                    } 
                    return make_pair(sx * x, sy * y);
                };

                // Calculate translation using light 1
                auto [x1, y1] = transform(1);

                int dx = p1.first - x1;
                int dy = p1.second - y1;

                auto position = [&](int id) {
                    auto [x, y] = transform(id);

                    return make_pair(x + dx, y + dy);
                };

                // Check the remaining reference lights
                if (position(2) == p2 && position(3) == p3) {
                    auto [x, y] = position(2026);
                    cout << x << "," << y << endl;

                    return 0;
                }
            }
        }
    }

    cout << "Something went wrong" << endl;

}