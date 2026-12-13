/*
Complexity O(N * M), N: number of rows and M: number of columns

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
        3.4.3 If the neighbor is a known trace that connects towards the current tile, add the direction to both required and possible
        3.4.4 ERlse ignore that direction
    3.5 If required contains exactly two directions
        then repair the tile using these directions
    3.6 Else if possible contains exactly two directions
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
#include <fstream>

using namespace std;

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

long long solve(vector<string>& grid) {
    if (grid.empty()) return 0;

    int n = grid.size();
    int m = grid[0].size();
    queue<pair<int, int>> q;
    auto inside = [&](int r, int c) {
        return r >= 0 && r < n && c >= 0 && c < m;
    };

    for (int r=0; r<n; r++) {
        for (int c=0; c<m; c++) {
            if (grid[r][c] == '.') {
                q.push({r, c});
            }
        }
    }

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop();

        if (grid[r][c] != '.') {
            continue;
        }

        int required = 0;
        int possible = 0;
        for (int d=0; d<4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (!inside(nr, nc)) {
                continue;
            }
            if (grid[nr][nc] == '#') {
                continue;
            }

            char neighbor = grid[nr][nc];
            if (neighbor == '.') {
                possible |= dir[d];
                continue;
            }

            int opposite = dir[(d + 2) % 4];
            if (masks.at(neighbor) & opposite) {
                required |= dir[d];
                possible |= dir[d];
            }
        }

        int mask = 0;

        // Case 1: Exactly two required connections
        if (__builtin_popcount(required) == 2) {
            mask = required;
        }

        // Case 2: Exactly two possible connections
        else if (__builtin_popcount(possible) == 2) {
            mask = possible;
        }

        // Cannot uniquely determine this tile
        else {
            continue;
        }

        // Repair the tile
        grid[r][c] = shapes.at(mask);

        // Reconsider its damaged neighbors
        for (int d=0; d<4; d++) {
            int nr = r + dr[d];
            int nc = c + dc[d];

            if (inside(nr, nc) && grid[nr][nc] == '.') {
                q.push({nr, nc});
            }
        }
    }

    long long ans = 0;
    for (int r=0; r<n; r++) {
        for (int c=0; c<m; c++) {
            char tile = grid[r][c];
            if (tile == '#' || tile == '.') {
                continue;
            }

            long long factor = 1LL + r + 1000LL * c;
            ans += printTime.at(tile) * factor;
        }
    }

    return ans;
}

int main() {
    ifstream file("input.txt");
    string line;

    vector<string> grid;
    while (getline(file, line)) {
        grid.push_back(line);
    }

    cout << solve(grid) << endl;
}
