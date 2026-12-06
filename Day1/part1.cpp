/*
Complexity O(n log k) where k the number of distinct elements

Algorithm:
1. Read input and store it in a map: map[i] = number of occurences of i, i: distinct elements
2. Iterate through the map and find the top 3 elements with the highest occurences
3. Multiply the top 3 elements and print the result
*/ 

#include <iostream>
#include <map>
#include <fstream>

using namespace std;

int first = 0, second = 0, third = 0;
string first_num, second_num, third_num;

void find_top3 (string _first, int _second) {
    if (_second > first) {
        int first_backup = first;
        string first_num_backup = first_num;

        first = _second;
        first_num = _first;
        if (first != 0) {
            find_top3(first_num_backup, first_backup);
        }
    }
    else if (_second > second) {
        int second_backup = second;
        string second_num_backup = second_num;

        second = _second;
        second_num = _first;
        if (second != 0) {
            find_top3(second_num_backup, second_backup);
        }
    }
    else if (_second > third) {
        int third_backup = third;
        string third_num_backup = third_num;

        third = _second;
        third_num = _first;
        if (third != 0) {
            find_top3(third_num_backup, third_backup);
        }
    }
}

int main() {
    ifstream file("input.txt");

    map<string, int> counter;

    string line;
    while (getline(file, line)) {
        counter[line] += 1;
    }

    for (auto i : counter) {
        find_top3(i.first, i.second);
    }

    int solu1 = stoi(first_num);
    int solu2 = stoi(second_num);
    int solu3 = stoi(third_num);

    cout << solu1 * solu2 * solu3 << endl;
}