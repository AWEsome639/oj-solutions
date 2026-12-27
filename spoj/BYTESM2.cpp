#include <bits/stdc++.h>
using namespace std;

// BYTESM2 - Philosopher's Stone
// DP, rolling array, long long

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int h, w;
        cin >> h >> w;
        vector<vector<int>> grid(h, vector<int>(w));
        for (int i = 0; i < h; ++i)
            for (int j = 0; j < w; ++j)
                cin >> grid[i][j];

        vector<long long> prev(w, 0), curr(w, 0);
        // Initialize first row
        for (int j = 0; j < w; ++j)
            prev[j] = grid[0][j];

        for (int i = 1; i < h; ++i) {
            for (int j = 0; j < w; ++j) {
                long long best = prev[j];
                if (j > 0) best = max(best, prev[j-1]);
                if (j+1 < w) best = max(best, prev[j+1]);
                curr[j] = grid[i][j] + best;
            }
            swap(prev, curr);
        }

        long long ans = *max_element(prev.begin(), prev.end());
        cout << ans << '\n';
    }
    return 0;
}
