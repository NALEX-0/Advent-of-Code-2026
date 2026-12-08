/*
Complexity O(n^3). If each row fits into a single machine word, otherwise O(n^4) due to bitset operations

Algorithm:
1. Read the input and convert each row into a bitset (# → 1, . → 0)
2. Initialize a counter res = 0.
3. Iterate over every valid displacement vector (a,b), where: a >= 1, b >= 0, a + b < min(R,C)
4. Iterate over every valid starting row y, where y + a + b < R
5. Retrieve the four bitsets corresponding to the potential corners:
    - A = forest[y]
    - B = forest[y + b]
    - C = forest[y + a + b]
    - D = forest[y + a]
6. Align the bitsets with the starting column of A:
    - Shift B right by a
    - Shift C right by a - b (or left by b - a if b > a)
    - Shift D left by b
7. Perform a bitwise AND: valid = A & B & C & D
8. Count the set bits using popcount and add them to res
9. Return res
*/

#include <iostream>
#include <bitset>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>

using namespace std;

constexpr int MAX_COLS = 2048;

int main() {
    ifstream file("input.txt");

    vector<bitset<MAX_COLS>> forest;
    string line;
    int cols = 0;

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

    int rows = forest.size();
    int limit = min(rows, cols);

    long long res = 0;

    // Iterate over all square sizes and orientations
    for (int a=1; a<limit; a++) {
        for (int b = 0; a + b < limit; b++) {

            // Iterate over all valid starting rows
            for (int y = 0; y + a + b < rows; y++) {
                auto A = forest[y];
                auto B = forest[y + b] >> a;
                auto D = forest[y + a] << b;
                auto C = forest[y + a + b];

                if (a >= b) {
                    C >>= (a - b);
                } 
                else {
                    C <<= (b - a);
                }

                auto valid = A & B & C & D;
                res += valid.count();
            }
        }
    }
    
    cout << res << endl;
}