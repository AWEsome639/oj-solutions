#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Input variables
    int H, W;
    cin >> H >> W;
    vector<string> S(H);
    for (int i = 0; i < H; ++i) {
        cin >> S[i];
    }

    // Find the minimal rectangle covering all black cells
    int min_row = H, max_row = -1, min_col = W, max_col = -1;
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            if (S[i][j] == '#') {
                if (i < min_row) min_row = i;
                if (i > max_row) max_row = i;
                if (j < min_col) min_col = j;
                if (j > max_col) max_col = j;
            }
        }
    }

    // Check all cells
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            // Inside the rectangle: must not be white
            if (min_row <= i && i <= max_row && min_col <= j && j <= max_col) {
                if (S[i][j] == '.') {
                    cout << "No" << endl;
                    return 0;
                }
            }
            // Outside the rectangle: must not be black
            else {
                if (S[i][j] == '#') {
                    cout << "No" << endl;
                    return 0;
                }
            }
        }
    }

    cout << "Yes" << endl;
    return 0;
}
