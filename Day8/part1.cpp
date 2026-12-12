/*
Complexity O(k + s), where k: start + lenght and s: seed 

Algorithm:
1. Read the input extract seed, start and length
2. Initialize the string pass with the value of seed and set i = 0
3. While pass is smaller than start + length:
  3.1 Iterate over the characters of pass from index 2*i down to index i
  3.2 Append each character to the end of pass (effectively appending the substring in reverse)
  3.3 Increment i by 1
4. Extract the password from pass, starting at index start - 1
5. Print the password
*/

#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

using namespace std;

int main() {
    ifstream file("input.txt");
    string line;

    string s1, s2;
    string seed, start_s, length_s;

    getline(file, line);
    stringstream ss1(line);
    ss1 >> s1 >> seed;
    getline(file, line);
    stringstream ss2(line);
    ss2 >> s1 >> s2 >> start_s;
    getline(file, line);
    stringstream ss3(line);
    ss3 >> s1 >> s2 >> length_s;

    int start = stoi(start_s); 
    int length = stoi(length_s);
    
    string pass = seed;
    int i = 0;
    while (pass.size() < start + length - 1) {
        for (int j=i*2; j>=i; j--) {
            pass.push_back(pass[j]);
        }
        i++;
    }

    string password = pass.substr(start - 1, length);
    
    cout << password << endl;
}