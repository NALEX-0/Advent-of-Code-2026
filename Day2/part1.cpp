/*
Complexity O(n)

Algorithm:
1. Read input and store it in a string
2. Assigns each color a numerical position in the circular sequence: r → o → y → g → b → v → r
3. Initializes the total distance to 0 and the current position to r
4. Iterates through each color of the input:
    4.1 Calculates the difference between the target and current color positions
    4.2 If the difference is negative or zero, adds 6 to account for the rotation
    4.3 Adds the difference to the total distance and updates the current position to the target color
5. Prints the total distance travelled
*/

#include <iostream>
#include <string>
#include <map>
#include <fstream>

using namespace std;

map<char, int> color_dist = {
    {'r', 1},
    {'o', 2},
    {'y', 3},
    {'g', 4},
    {'b', 5},
    {'v', 6}
};

const int colors_num = 6;
const char starting_position = 'r';

int main() {
    ifstream file("input.txt");

    string input;
    getline(file, input);

    int distance = 0;
    char current_position = starting_position;

    for (auto c : input) {
        if (color_dist[c] - color_dist[current_position] <= 0) {
            distance += colors_num;
        }
        distance += color_dist[c] - color_dist[current_position];
        current_position = c;
    }

    cout << distance << endl;
}