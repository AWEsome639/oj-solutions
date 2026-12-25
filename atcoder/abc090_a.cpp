#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // declare a 3x3 grid of chars
    char grid[3][3];
    // read the grid from input
    for (int i = 0; i < 3; ++i) {
        string s;
        cin >> s;
        for (int j = 0; j < 3; ++j) {
            grid[i][j] = s[j];
        }
    }
    // output the diagonal from top-left to bottom-right
    for (int i = 0; i < 3; ++i) {
        cout << grid[i][i];
    }
    cout << endl;
    return 0;
}
