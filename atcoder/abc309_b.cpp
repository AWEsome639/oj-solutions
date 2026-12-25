#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<string> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }
    vector<string> B = A; // Copy for output

    // Collect outer layer positions in clockwise order
    vector<pair<int, int>> pos;
    // Top row
    for (int j = 0; j < N; ++j) pos.emplace_back(0, j);
    // Right column (excluding top)
    for (int i = 1; i < N; ++i) pos.emplace_back(i, N - 1);
    // Bottom row (excluding rightmost)
    for (int j = N - 2; j >= 0; --j) pos.emplace_back(N - 1, j);
    // Left column (excluding bottom and top)
    for (int i = N - 2; i >= 1; --i) pos.emplace_back(i, 0);

    // Store the values in order
    vector<char> vals;
    for (auto p : pos) {
        vals.push_back(A[p.first][p.second]);
    }
    // Shift clockwise by one
    rotate(vals.rbegin(), vals.rbegin() + 1, vals.rend());
    // Write back to B
    for (size_t k = 0; k < pos.size(); ++k) {
        B[pos[k].first][pos[k].second] = vals[k];
    }
    // Output
    for (int i = 0; i < N; ++i) {
        cout << B[i] << '\n';
    }
    return 0;
}
