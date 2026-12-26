#include <bits/stdc++.h>
// ASCII only comments
using namespace std;

// Function to determine if cell (i, j) is black ('#') or white ('.')
char get_cell(int i, int j) {
    // While there are digits left
    while (i > 0 || j > 0) {
        // If both i and j mod 3 are 1, it's in the center block
        if (i % 3 == 1 && j % 3 == 1) return '.';
        i /= 3;
        j /= 3;
    }
    return '#';
}

int main() {
    int N;
    cin >> N;
    int sz = 1;
    for (int k = 0; k < N; ++k) sz *= 3;
    for (int i = 0; i < sz; ++i) {
        for (int j = 0; j < sz; ++j) {
            cout << get_cell(i, j);
        }
        cout << '\n';
    }
    return 0;
}
