#include <bits/stdc++.h>
using namespace std;

// ASCII only comments

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    while (true) {
        int n, m, r, c;
        cin >> n >> m >> r >> c;
        if (n == 0 && m == 0 && r == 0 && c == 0) break;

        vector<vector<int>> target(n, vector<int>(m));
        for (int i = 0; i < n; ++i) {
            string s;
            cin >> s;
            for (int j = 0; j < m; ++j) {
                target[i][j] = s[j] - '0';
            }
        }

        // 2D difference array for flip operations
        vector<vector<int>> diff(n+2, vector<int>(m+2, 0));
        int ans = 0;

        // prefix xor for current flip state
        for (int i = 0; i < n; ++i) {
            int row_xor = 0;
            vector<int> col_xor(m+2, 0);
            for (int j = 0; j < m; ++j) {
                // Compute current flip state at (i,j)
                // Use inclusion-exclusion principle for 2D difference array
                // But since we only ever add +1 to rectangles, and only query at (i,j), we can do prefix xor
                if (i > 0) diff[i][j] ^= diff[i-1][j];
                if (j > 0) diff[i][j] ^= diff[i][j-1];
                if (i > 0 && j > 0) diff[i][j] ^= diff[i-1][j-1];

                int cur = diff[i][j] & 1; // 0 or 1
                if (cur != target[i][j]) {
                    // Need to flip at (i,j)
                    if (i + r > n || j + c > m) {
                        ans = -1;
                        goto done;
                    }
                    ++ans;
                    // Apply flip: add 1 to rectangle (i,j)-(i+r-1,j+c-1) in difference array
                    diff[i][j] ^= 1;
                    diff[i+r][j] ^= 1;
                    diff[i][j+c] ^= 1;
                    diff[i+r][j+c] ^= 1;
                }
            }
        }
    done:
        cout << ans << '\n';
    }
    return 0;
}
