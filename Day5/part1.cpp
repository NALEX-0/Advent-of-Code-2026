/*
Complexity O(n^3)

Algorithm:
1. Initialize vector<set<long long>> states(4).
2. Insert 0 into states[0].
3. For each depth from 1 to 3:
   3.1 Iterate over every number in states[depth - 1].
   3.2 Apply every available button to that number.
   3.3 Insert the resulting number into states[depth].
4. Merge all four sets into a single set.
5. Calculate the sum of all elements in the final set.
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
    vector<set<int>> states(4);

    states[0].insert(0);
    for (int depth=1; depth<=3; depth++) {
        states[depth] = states[depth - 1];

        for (int value : states[depth - 1]) {
            for (string button : buttons) {
                int next = applyButton(value, button);
                states[depth].insert(next);
            }
        }
    }

    int sum = 0;

    for (int value : states[3]) {
        sum += value;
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