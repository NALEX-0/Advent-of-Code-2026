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
    string baaarcode;
    while (getline(file, barcode)) {
        if (barcode == "\n") {
            continue;
        }
        baaarcode += barcode;
    }

    long long res = min_inst(baaarcode);
    cout << res << endl;
}