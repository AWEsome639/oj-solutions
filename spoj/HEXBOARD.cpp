#include <bits/stdc++.h>
using namespace std;

// ASCII Hexagonal Board Generator

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    while (cin >> N, N != -1) {
        int W = 4 * N - 1;

        // Top N rows
        for (int k = 0; k < N; ++k) {
            int spaces = 2 * (N - 1 - k) + 1;
            cout << string(spaces, ' ') << '_';
            for (int i = 0; i < k; ++i) cout << "/ \\_";
            cout << '\n';
        }

        // Middle 2N rows
        for (int j = 0; j < 2 * N; ++j) {
            if (j % 2 == 0) {
                // Even row: "/ \" then (N-1) copies of "_/ \"
                cout << "/ \\";
                for (int i = 0; i < N - 1; ++i) cout << "_/ \\";
            } else {
                // Odd row: "\_/" then (N-1) copies of " \_/"
                cout << "\\_/";
                for (int i = 0; i < N - 1; ++i) cout << " \\_/";
            }
            cout << '\n';
        }

        // Bottom N-1 rows
        for (int m = 0; m < N - 1; ++m) {
            int spaces = 2 * (m + 1);
            cout << string(spaces, ' ') << "\\_/";
            for (int i = 0; i < N - 2 - m; ++i) cout << " \\_/";
            cout << '\n';
        }

        cout << "***\n";
    }
    return 0;
}
