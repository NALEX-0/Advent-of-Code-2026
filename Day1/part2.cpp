#include <iostream>
#include <map>
#include <fstream>

using namespace std;

int first = INT_MAX, second = INT_MAX, third = INT_MAX;
string first_num, second_num, third_num;

void find_bottom3(string _first, int _second) {
    if (_second < first) {
        third = second;
        third_num = second_num;

        second = first;
        second_num = first_num;

        first = _second;
        first_num = _first;
    }
    else if (_second < second) {
        third = second;
        third_num = second_num;

        second = _second;
        second_num = _first;
    }
    else if (_second < third) {
        third = _second;
        third_num = _first;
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
        find_bottom3(i.first, i.second);
    }

    int solu1 = stoi(first_num);
    int solu2 = stoi(second_num);
    int solu3 = stoi(third_num);

    cout << solu1 << " " << solu2 << " " << solu3 << endl;

    cout << solu1 * solu2 * solu3 << endl;
}