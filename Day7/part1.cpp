/*
Complexity O(n), where n number of nodes and memoization guarantees that each node is only calculated once.

Algorithm:
1. Read input and store each location in an map<string, Node>
2. For each node, store:
    2.1 Its instruction type (ABSOLUTE, RELATIVE, or BETWEEN)
    2.2 Its coordinates or relative offsets, if applicable
    2.3 The names of its dependencies
3. Create a recursive function dfs(name) that returns the coordinates of a location
4. If the location has already been calculated, return its cached coordinates (memoization)
5. Otherwise, depending on the instruction type:
    5.1 ABSOLUTE: Return the stored coordinates
    5.2 RELATIVE: Recursively calculate the dependency's coordinates and add the offsets
    5.3 BETWEEN: Recursively calculate both dependencies and compute their midpoint
6. Cache the calculated coordinates before returning them
7. Call dfs("SHOVEL") and print the coordinates
*/

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <fstream>

using namespace std;


#define Point pair<int, int>

enum Type {
    ABSOLUTE,
    RELATIVE,
    BETWEEN
};

struct Node {
    Type type;
    int x = 0, y = 0;
    string a, b;
};

map<string, Node> graph;
map<string, Point> memo;

Point parseCoordinates(string s) {
    int pos = s.find(',');

    return {
        stoi(s.substr(0, pos)),
        stoi(s.substr(pos + 1))
    };
}

Point dfs(string name) {
    if (memo.count(name)) {
        return memo.at(name);
    }

    Node node = graph.at(name);
    Point result;

    if (node.type == ABSOLUTE) {
        result = {node.x, node.y};
    }
    else if (node.type == RELATIVE) {
        auto [x, y] = dfs(node.a);
        result = {
            x + node.x,
            y + node.y
        };
    }
    else if (node.type == BETWEEN) {
        auto [x1, y1] = dfs(node.a);
        auto [x2, y2] = dfs(node.b);
        result = {
            (x1 + x2) / 2,
            (y1 + y2) / 2
        };
    }

    memo[name] = result;
    return result;
}

int main() {
    ifstream file("input.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string name, is, instruction;
        ss >> name >> is >> instruction;

        Node node;

        if (instruction == "at") { // ie: A is at 10606,13707
            string coordinates;
            ss >> coordinates;

            auto [x, y] = parseCoordinates(coordinates);
            node.type = ABSOLUTE;
            node.x = x;
            node.y = y;
        }
        else if (instruction == "between") { // ie: D is between E and B
            string andWord;

            node.type = BETWEEN;
            ss >> node.a >> andWord >> node.b;
        }
        else { // ie: B is +17,-161 from A
            string from;

            auto [dx, dy] = parseCoordinates(instruction);
            node.type = RELATIVE;
            node.x = dx;
            node.y = dy;

            ss >> from >> node.a;
        }

        graph[name] = node;
    }

    auto [x, y] = dfs("SHOVEL");

    cout << x << "," << y << endl;

}