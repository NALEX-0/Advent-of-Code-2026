/*
Complexity O(n M + Mlog M), where M = size of the possible state space (10,000)

Algorithm:
1. Initialize vector<set<int>> states with one empty set
2. Initialize vector<bool> visited(10000, false)
3. Insert 0 into states[0] and mark visited[0] = true
4. Starting at depth 0, repeat while the current set is not empty:
    4.1 Create an empty set for the next depth
    4.2 For every value in the current set:
        4.2.1 Apply every available button
        4.2.2 If the resulting value exceeds 9999, ignore it
        4.2.3 If the resulting value has already been visited, ignore it
        4.2.4 If not mark it as visited, insert it into the next set and add it to the sum
    4.3 Append the next set to states
    4.4 Increment the depth
5. Return the sum
*/

#include <iostream>
#include <vector>
#include <set>
#include <string>
#include <sstream>
#include <fstream>

using namespace std;

int applyButton(int x, string button) {
    // Backspace
    if (button == "bksp") {
        return x / 10;
    }

    // Octal conversion
    if (button == "oct") {
        stringstream ss;
        ss << oct << x;
        return stoi(ss.str());
    }

    // Multiplication
    if (button[0] == '*') {
        return x * stoi(button.substr(1));
    }

    // Division
    if (button[0] == '/') {
        return x / stoi(button.substr(1));
    }

    // Replacement
    int arrow = button.find("->");
    if (arrow != string::npos) {
        string a = button.substr(0, arrow);
        string b = button.substr(arrow + 2);

        string s = to_string(x);
        int pos = 0;
        while ((pos = s.find(a, pos)) != string::npos) {
            s.replace(pos, a.length(), b);
            pos += b.length();
        }

        return stoi(s);
    }

    // Append
    return stoi(to_string(x) + button);
}

int solve(vector<string> buttons) {
    vector<set<int>> states(1);
    vector<bool> visited(10000, false);

    states[0].insert(0);
    visited[0] = true;
    int sum = 0;
    int depth = 0;
    while (!states[depth].empty()) {
        set<int> nextStates;
        for (int value : states[depth]) {
            for (string button : buttons) {
                int next = applyButton(value, button);
                if (next > 9999) {
                    continue;
                }

                if (visited[next]) {
                    continue;
                }

                visited[next] = true;
                nextStates.insert(next);
                sum += next;
            }
        }
        states.push_back(nextStates);
        depth++;
    }
    return sum;
}


int main() {
    ifstream file("input.txt");

    vector<string> buttons;
    string token;

    while (file >> token) {
        buttons.push_back(
            token.substr(1, token.size() - 2)
        );
    }

    cout << solve(buttons) << endl;
}