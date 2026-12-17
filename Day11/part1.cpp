/*
Complexity O(N)

Algorithm:
1. Read the input
2. Initialize acc = 2026
3. For each instruction:
    3.1 Parse the operation and the operand X
    3.2 Check if the instruction contains a condition
    3.3 If it contains one:
        3.3.1 Extract the comparison operator (< or >) and value Y
        3.3.2 Evaluate the condition using the current value of acc
        3.3.3 If the condition is false, skip the instruction
    3.4 Execute the arithmetic operation:
        3.4.1 If the operation is acc + X, set acc = acc + X
        3.4.2 If the operation is X - acc, set acc = X - acc
4. Return the final value of acc
*/

#include <iostream>
#include <sstream>
#include <string>
#include <fstream>

using namespace std;

int main() {
    ifstream file("input.txt");
    string line;
    
    long long acc = 2026;

    while (getline(file, line)) {
        stringstream ss(line);
        string lhs, eq, a, op, b;

        ss >> lhs >> eq >> a >> op >> b;
        string condition;
        if (ss >> condition) {
            string reg;
            char cmp;
            long long y;

            ss >> reg >> cmp >> y;

            if (cmp == '<' && acc >= y) {
                continue;
            }

            if (cmp == '>' && acc <= y) {
                continue;
            }
        }

        if (a == "acc") {
            acc += stoll(b);
        } 
        else {
            acc = stoll(a) - acc;
        }
    }

    cout << acc << endl;
}
