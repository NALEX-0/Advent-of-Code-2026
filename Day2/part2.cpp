/*
Complexity O(n)

Algorithm: 
1. Read input and store it in a string
2. Assigns each color a numerical position in the circular sequence: r → o → y → g → b → v → r
2. Counts the occurrences of each color and store them in a map
3. Initializes the total distance to 0 and the current position to r
4. Iterates once for each distinct color:
    4.1 Examine all remaining colors and skip those already processed
    4.2 Calculates the distance from the current position to each color, and selects the
    one with the higher distnce (greedy)
    4.3 Adds the distance required to reach the selected color for the first time
    4.4 Add a full rotation (6 steps) for every additional occurrence 
    4.5 Mark the selected color as processed, by making its value 0
    4.6 Updates the current position to the selected color
5. Prints the total distance travelled
*/

#include <iostream>
#include <string>
#include <map>
#include <fstream>

using namespace std;

const string color_order = "roygbv";
const int colors_num = 6;
const char starting_position = 'r';

map<char, int> color_dist = {
    {'r', 1},
    {'o', 2},
    {'y', 3},
    {'g', 4},
    {'b', 5},
    {'v', 6}
};

int main() {
    ifstream file("input.txt");

    string input;
    getline(file, input);

    map<char, int> color_count;
    for (auto c : input) {
        color_count[c] += 1;
    }

    char current_position = starting_position;
    long long result = 0;
    for (int j = 0; j < color_count.size(); j++) {
        int highest_distance = 0;
        char highest_distance_color = current_position;
        for (auto i : color_count) {
            if (i.second == 0) {
                continue;
            }
            int distance = color_dist[i.first] - color_dist[current_position];
            if (distance <= 0) {
                distance += colors_num;
            }
            if (distance > highest_distance) {
                highest_distance = distance;
                highest_distance_color = i.first;
            }
        }

        result += highest_distance;
        result += (color_count[highest_distance_color] - 1) *  colors_num * 1LL;

        color_count[highest_distance_color] = 0;
        current_position = highest_distance_color;
    }
    cout << result << endl;
}
