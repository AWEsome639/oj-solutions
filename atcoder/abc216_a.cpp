#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    string s;
    cin >> s; // Read input as string

    // Find the position of '.'
    size_t pos = s.find('.');

    // Extract X and Y
    int X = stoi(s.substr(0, pos));
    int Y = s[pos + 1] - '0';

    // Output according to the value of Y
    if (0 <= Y && Y <= 2) {
        cout << X << '-' << endl;
    } else if (3 <= Y && Y <= 6) {
        cout << X << endl;
    } else {
        cout << X << '+' << endl;
    }

    return 0;
}
