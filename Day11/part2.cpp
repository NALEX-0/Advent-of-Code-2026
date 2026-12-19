/*
Complexity O(NK log(K)), N: the number of instructions and K: the maximum number of disjoint intervals

Algorithm:
1. Read the input and store all instructions in a vector
2. Initialize the intervals with [2026, 2026]
3. Iterate through the instructions in reverse order
4. For each instruction:
    4.1 Initialize an empty vector of predecessor intervals
    4.2 For each current interval [L, R]:
        4.2.1 Calculate the inverse interval:
            - For acc + X: [L - X, R - X]
            - For X - acc: [X - R, X - L]
        4.2.2 If the instruction is unconditional:
            - Insert the inverse interval
        4.2.3 Else:
            - Consider the executed branch:
                - Intersect the inverse interval with the
                  range satisfying the condition
                - Insert the interval if it is not empty
            - Consider the skipped branch:
                - Intersect the original interval with the
                  range not satisfying the condition
                - Insert the interval if it is not empty
    4.3 Sort the predecessor intervals by their left endpoint
    4.4 Merge overlapping and adjacent intervals
    4.5 Replace the current intervals with the merged intervals
5. Initialize answer = 0
6. For each remaining interval [L, R], add R - L + 1 to answer
7. Return the answer
*/

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <fstream>

using namespace std;


#define ll long long
#define pair pair<ll, ll>


struct Instruction {
    bool addition;
    ll x;

    bool conditional = false;
    char cmp = '\0';
    ll y = 0;

    pair inverse(pair interval) {
        auto [l, r] = interval;

        if (addition) {
            return {l - x, r - x};
        }
        return {x - r, x - l};
    }
};

// Restrict an interval according to the condition
pair restrictInterval(pair interval, Instruction& inst, bool executed) {
    auto [l, r] = interval;

    if (!inst.conditional) {
        return interval;
    }

    if (inst.cmp == '<') {
        if (executed) {
            r = min(r, inst.y - 1);
        }
        else {
            l = max(l, inst.y);
        }
    } 
    else {
        if (executed) {
            l = max(l, inst.y + 1);
        }
        else {
            r = min(r, inst.y);
        }
    }

    return {l, r};
}

// Merge overlapping and adjacent intervals
vector<pair> mergeIntervals(vector<pair>& intervals) {
    sort(intervals.begin(), intervals.end());

    vector<pair> merged;
    merged.push_back(intervals[0]);

    for (int i=1; i<intervals.size(); i++) {
        auto [l, r] = intervals[i];

        if (l <= merged.back().second + 1) {
            merged.back().second = max(merged.back().second, r);
        } 
        else {
            merged.push_back({l, r});
        }
    }
    return merged;
}

int main() {
    ifstream file("input.txt");
    string line;

    vector<Instruction> instructions;

    // Parse instructions
    while (getline(file, line)) {
        stringstream ss(line);
        string lhs, eq, a, op, b;

        ss >> lhs >> eq >> a >> op >> b;

        Instruction inst;
        inst.addition = (a == "acc");
        inst.x = stoll(inst.addition ? b : a);

        string condition;
        if (ss >> condition) {
            string reg;
            inst.conditional = true;
            ss >> reg >> inst.cmp >> inst.y;
        }

        instructions.push_back(inst);
    }

    vector<pair> current = {{2026, 2026}};

    int step = 0;

    // Reverse execution
    for (auto it=instructions.rbegin(); it!=instructions.rend(); it++) {
        Instruction& inst = *it;
        vector<pair> previous;

        for (auto interval : current) {
            // Case 1: Instruction was executed
            pair executed = restrictInterval(inst.inverse(interval), inst, true);
            if (executed.first <= executed.second) {
                previous.push_back(executed);
            }

            // Case 2: Instruction was skipped
            if (inst.conditional) {
                pair skipped = restrictInterval(interval, inst, false);

                if (skipped.first <= skipped.second) {
                    previous.push_back(skipped);
                }
            }
        }
        current = mergeIntervals(previous);

        cout << "Step: " << ++step << endl << instructions.size() << ",  Intervals: " << current.size() << endl;

    }

    // Count all integers in the disjoint intervals
    ll answer = 0;
    for (auto& [l, r] : current) {
        answer += r - l + 1;
    }

    cout << answer << endl;
}