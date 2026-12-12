/*
Complexity O(n^3)

Algorithm:
1. Parse all instructions
2. Assign an integer ID to every unique location
3. Construct an augmented matrix with N+2 columns, where N is the number of unique locations
4. Use the first N columns for the coefficients of the variables
5. Use the final two columns for the horizontal and vertical coordinates
6. Apply Gaussian elimination with partial pivoting, https://www.statlect.com/matrix-algebra/Gauss-Jordan-elimination, 
7. Skip columns without a valid pivot, since unrelated locations may be underdetermined
9. Extract and print its coordinates
*/

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <sstream>
#include <cmath>
#include <fstream>

using namespace std;


#define Point pair<double, double>

const string target = "X";

const double EPS = 1e-12;

enum Type {
    ABSOLUTE,
    RELATIVE,
    BETWEEN
};

struct Equation {
    Type type;
    int a, b = -1, c = -1;
    double x = 0, y = 0;
};

map<string, int> ids;
vector<Equation> equations;

int getId(string name) {
    if (!ids.count(name)) {
        int id = ids.size();
        ids[name] = id;
    }

    return ids.at(name);
}

Point parseCoordinates(string s) {
    int pos = s.find(',');

    return {
        stod(s.substr(0, pos)),
        stod(s.substr(pos + 1))
    };
}

int main() {
    ifstream file("input.txt");
    string line;

    while (getline(file, line)) {
        stringstream ss(line);

        string name, is, instruction;
        ss >> name >> is >> instruction;

        Equation eq;
        eq.a = getId(name);

        if (instruction == "at") {
            string coordinates;
            ss >> coordinates;

            auto [x, y] = parseCoordinates(coordinates);
            eq.type = ABSOLUTE;
            eq.x = x;
            eq.y = y;
        }
        else if (instruction == "between") {
            string b, andWord, c;
            ss >> b >> andWord >> c;

            eq.type = BETWEEN;
            eq.b = getId(b);
            eq.c = getId(c);
        }
        else {
            string from, b;
            ss >> from >> b;

            auto [dx, dy] = parseCoordinates(instruction);
            eq.type = RELATIVE;
            eq.b = getId(b);
            eq.x = dx;
            eq.y = dy;
        }

        equations.push_back(eq);
    }

    int n = ids.size();
    int m = equations.size();

    // Construct augmented matrix
    vector<vector<double>> mat(m, vector<double>(n + 2, 0));

    for (int i=0; i<m; i++) {
        const auto& eq = equations[i];

        if (eq.type == ABSOLUTE) {
            mat[i][eq.a] = 1;
        }
        else if (eq.type == RELATIVE) {
            mat[i][eq.a] += 1;
            mat[i][eq.b] -= 1;
        }
        else if (eq.type == BETWEEN) {
            mat[i][eq.a] += 2;
            mat[i][eq.b] -= 1;
            mat[i][eq.c] -= 1;
        }

        mat[i][n] = eq.x;
        mat[i][n + 1] = eq.y;
    }

    // pivot[col] = row containing the pivot
    vector<int> pivot(n, -1);

    // Gauss-Jordan elimination
    int row = 0;

    for (int col=0; col < n && row < m; col++) {
        // Find the best pivot
        int best = row;

        for (int i=row+1; i<m; i++) {
            if (abs(mat[i][col]) > abs(mat[best][col])) {
                best = i;
            }
        }

        // No pivot: free variable
        if (abs(mat[best][col]) < EPS) {
            continue;
        }

        swap(mat[row], mat[best]);
        pivot[col] = row;

        // Normalize pivot row
        double divisor = mat[row][col];

        for (int j=col; j<n+2; j++) {
            mat[row][j] /= divisor;
        }

        // Eliminate this variable from other rows
        for (int i=0; i<m; i++) {
            if (i == row) {
                continue;
            }
            double factor = mat[i][col];
            if (abs(factor) < EPS) {
                continue;
            }

            for (int j=col; j<n+2; j++) {
                mat[i][j] -= factor * mat[row][j];
            }

            mat[i][col] = 0;
        }
        row++;
    }

    // Check for inconsistent equations
    for (int i=0; i<m; i++) {
        bool zero = true;
        for (int j=0; j<n; j++) {
            if (abs(mat[i][j]) > EPS) {
                zero = false;
                break;
            }
        }
    
    }


    int targetId = ids.at(target);
    int targetRow = pivot[targetId];

    Point result = {
        mat[targetRow][n],
        mat[targetRow][n + 1]
    };

    cout << result.first << "," << result.second << endl;

}