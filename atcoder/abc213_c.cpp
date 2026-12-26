#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    int64_t H, W;
    int N;
    cin >> H >> W >> N;

    vector<pair<int, int>> pos(N);
    vector<int> rows, cols;

    // Read positions and collect unique rows and columns
    for (int i = 0; i < N; ++i) {
        int a, b;
        cin >> a >> b;
        pos[i] = {a, b};
        rows.push_back(a);
        cols.push_back(b);
    }

    // Remove duplicates and sort
    sort(rows.begin(), rows.end());
    rows.erase(unique(rows.begin(), rows.end()), rows.end());
    sort(cols.begin(), cols.end());
    cols.erase(unique(cols.begin(), cols.end()), cols.end());

    // Map original row/col to compressed row/col
    unordered_map<int, int> row_map, col_map;
    for (int i = 0; i < (int)rows.size(); ++i) {
        row_map[rows[i]] = i + 1; // 1-based
    }
    for (int i = 0; i < (int)cols.size(); ++i) {
        col_map[cols[i]] = i + 1; // 1-based
    }

    // Output the new positions
    for (int i = 0; i < N; ++i) {
        int new_row = row_map[pos[i].first];
        int new_col = col_map[pos[i].second];
        cout << new_row << " " << new_col << "\n";
    }

    return 0;
}
