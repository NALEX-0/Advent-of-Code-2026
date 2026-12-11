/*
Complexity O(V), since every vertex has at most four neighbors O(n^2)

Algorithm:
1. Construct the undirected graph using an adjacency list (vector<set<int>>)
2. Identify all boundary vertices (vertices with degree less than 4)
3. Initialize a queue and a visited vector
4. Insert all boundary vertices into the queue and mark them as visited.
5. While the queue is not empty:
    5.1 Remove the front vertex.
    5.2 For each unvisited neighbor, mark it as visited and insert it into the queue.
6. Return the last vertex removed from the queue, which corresponds to the center of the grid.
*/

#include <iostream>
#include <vector>
#include <set>
#include <queue>
#include <sstream>
#include <string>
#include <algorithm>
#include <fstream>

using namespace std;

int main() {
    ifstream file("input.txt");

    vector<set<int>> graph(10000);
    queue<int> q;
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

    vector<bool> visited(graph.size(), false);

    for (int i=1; i<graph.size(); i++) {
        if (graph[i].size() < 4) {
            q.push(i);
            visited[i] = true;
        }
    }

    int center = -1;
    while (!q.empty()) {
        center = q.front();
        q.pop();

        for (int v : graph[center]) {
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    cout << center << endl;
}