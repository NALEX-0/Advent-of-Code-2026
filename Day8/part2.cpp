/*
Complexity O(s + l log k), where k: start + length, l: length and s: seed 

Algorithm:
1. Read the input extract seed, start and length
2. Add 100000000000000 to start
3. Initialize an empty string password
4. For each of the length required password characters:
    4.1 Calculate its absolute position using 0-based indexing
    4.2 While the position is outside the original seed:
        4.2.1 Use binary search to identify the iteration during which 
            the character was appended, using the triangular number formula: L(k) = S + k * (k + 1) / 2
        4.2.2 Calculate the string length before that iteration
        4.2.3 Calculate the characters offset in the appended substring
        4.2.4 Map the position back to its original position
    4.3 Retrieve and append to password the corresponding character from the original seed
5. Print the password
*/

#include <iostream>
#include <string>
#include <sstream>
#include <fstream>

using namespace std;

#define ll long long

const ll fuck_you_warden = 100000000000000LL;

// Find the character at a given 0-based position
char getChar(string seed, ll pos) {
    ll n = seed.size();
    while (pos >= n) {
        ll low = 1, high = 1;

        // Find an upper bound for binary search.
        while ((n + high * (high + 1) / 2) <= pos) {
            high *= 2;
        }

        // Find the iteration that generated this character
        while (low < high) {
            ll mid = low + (high - low) / 2;
            if (n + mid * (mid + 1) / 2 > pos) {
                high = mid;
            }
            else {
                low = mid + 1;
            }
        }

        ll k = low;

        // String length before iteration k
        ll previous = n + k * (k - 1) / 2;

        // Position inside the appended substring
        ll offset = pos - previous;

        // Map back to the original character position
        pos = 2 * (k - 1) - offset;
    }
    return seed[pos];
}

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

    ll start = stoll(start_s) + fuck_you_warden;
    ll length = stoll(length_s);

    string password;
    for (ll i=0; i<length; i++) {
        password.push_back(getChar(seed, start - 1 + i));
    }

    cout << password << endl;
}