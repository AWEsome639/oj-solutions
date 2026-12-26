#include <bits/stdc++.h>
using namespace std;

// Pin to column mapping (0-based index)
// Columns: 0 1 2 3 4 5 6
// Pins:    7 4 2 1 3 5 6 8 9 10
// Index:   0 1 2 3 4 5 6 7 8 9
// Columns:
// 0: 7
// 1: 4
// 2: 2,8
// 3: 1,5
// 4: 3,9
// 5: 6
// 6: 10

int main() {
    string S;
    cin >> S;

    // If pin 1 is standing, not a split
    if (S[0] == '1') {
        cout << "No" << endl;
        return 0;
    }

    // Columns definition: each vector contains the indices (0-based) of pins in that column
    vector<vector<int>> columns = {
        {6},        // column 0: pin 7
        {3},        // column 1: pin 4
        {1,7},      // column 2: pins 2,8
        {0,4},      // column 3: pins 1,5
        {2,8},      // column 4: pins 3,9
        {5},        // column 5: pin 6
        {9}         // column 6: pin 10
    };

    // For each column, check if it has at least one standing pin
    vector<bool> col_has_standing(7, false);
    for (int i = 0; i < 7; ++i) {
        for (int idx : columns[i]) {
            if (S[idx] == '1') {
                col_has_standing[i] = true;
                break;
            }
        }
    }

    // Now, check for two columns with standing pins, separated by at least one column with no standing pins
    // i < j, col_has_standing[i] && col_has_standing[j], and there exists k in (i+1, j-1) with !col_has_standing[k]
    for (int i = 0; i < 7; ++i) {
        if (!col_has_standing[i]) continue;
        for (int j = i+1; j < 7; ++j) {
            if (!col_has_standing[j]) continue;
            bool has_empty_between = false;
            for (int k = i+1; k < j; ++k) {
                if (!col_has_standing[k]) {
                    has_empty_between = true;
                    break;
                }
            }
            if (has_empty_between) {
                cout << "Yes" << endl;
                return 0;
            }
        }
    }

    cout << "No" << endl;
    return 0;
}
