/*
Complexity O(n^2)

Algorithm:
1. Read the input and convert each row into a bitset (# → 1, . → 0)
2. Initialize a counter res = 0
3. Iterate over every unique pair of rows i and j, where j > i
    3.1 Calculate the vertical distance: d = j - i
    3.2 If d >= cols then break, we cant have square
    3.3 Do a bitwise AND between the two rows to find common trees
    3.4 If common has no set bits continue to the next pair
    3.5 Shift common right by d positions, to find trees that are d distance apart
    3.6 Perform another bitwise AND between common and the shifted version to find valid squares
    3.7 Count the set bits using popcount and add them to res
4. Prints the total squares found
*/

#include <iostream>
#include <bitset>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

constexpr int MAX_COLS = 2048; // Dont worry it works -_-

int main() {
    ifstream file("input.txt");

    vector<bitset<MAX_COLS>> forest;
    int cols = 0;
    string line;
    
    while (getline(file, line)) {
        cols = line.size();
        bitset<MAX_COLS> row;
        for (int c=0; c<cols; c++) {
            if (line[c] == '#') {
                row.set(c);
            }
        }
        forest.push_back(row);
    }

    long long res = 0;
    int rows = forest.size();

    for (int i=0; i<rows; i++) {
        for (int j=i+1; j<rows; j++) { 
            int distance = j - i;
            if (distance >= cols) {
                break;
            }

            auto common = forest[i] & forest[j];
            if (common.none()) {
                continue;
            }

            auto shifted = common >> distance;
            auto valid = common & shifted;
            res += valid.count();
        }
    }

    cout << res << endl;
}