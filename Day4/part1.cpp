/*
Complexity O(n^2)

Algorithm:
1. For each barcode of length n, iterate over all possible pattern lengths k = 1, 2, ..., n
2. Initialize an empty pattern of length k
3. Iterate over every character of the barcode
    3.1 If the character is ?, skip 
    3.2 Calculate the corresponding pattern index j = i mod k
    3.3 If pattern[j] is empty, assign the current character to it
    3.4 If pattern[j] contains a different character, reject the current pattern length
4. The first valid pattern is guaranteed to be the minimum
5. Return the sum of all minimum pattern lengths for all barcodes
*/

#include <iostream>
#include <string>
#include <fstream>

using namespace std;

int min_inst(string barcode) {
    for (int k=1; k<=barcode.size(); k++) {
        string pattern(k, '?');
        bool valid = true;

        for (int i=0; i<barcode.size(); i++) {
            if (barcode[i] == '?') {
                continue;
            }

            int j = i % k;
            if (pattern[j] == '?') {
                pattern[j] = barcode[i];
            } 
            else if (pattern[j] != barcode[i]) {
                valid = false;
                break;
            }
        }
        if (valid) {
            return k;
        }
    }
    return barcode.size();
}

int main() {
    ifstream file("input.txt");

    string barcode;
    long long res = 0;
    while (getline(file, barcode)) {
        res += min_inst(barcode);
    }

    cout << res << endl;
}