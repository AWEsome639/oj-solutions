#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    while (cin >> s) {
        int n = (int)s.size();
        if (n == 0) { cout << 0 << '\n'; continue; }
        vector<vector<array<char,2>>> R(n, vector<array<char,2>>(n, {0,0}));
        vector<vector<int>> F(n, vector<int>(n, n));
        for (int i = 0; i < n; i++) {
            R[i][i][0] = (s[i] == 'a');
            R[i][i][1] = (s[i] == 'b');
            F[i][i] = 1;
        }
        for (int len = 3; len <= n; len++) {
            for (int l = 0; l + len - 1 < n; l++) {
                int r = l + len - 1;
                for (int y = 0; y < 2; y++) {
                    bool hit = false;
                    for (int x = 0; x < 2 && !hit; x++) {
                        for (int p = l; p <= r - 2 && !hit; p++) {
                            if (!R[l][p][x]) continue;
                            for (int q = p + 1; q <= r - 1 && !hit; q++) {
                                if (R[q+1][r][x] && R[p+1][q][y]) hit = true;
                            }
                        }
                    }
                    R[l][r][y] = hit;
                }
            }
        }
        for (int len = 2; len <= n; len++) {
            for (int l = 0; l + len - 1 < n; l++) {
                int r = l + len - 1;
                if (R[l][r][0] || R[l][r][1]) { F[l][r] = 1; continue; }
                int best = len;
                for (int k = l; k < r; k++)
                    best = min(best, F[l][k] + F[k+1][r]);
                F[l][r] = best;
            }
        }
        cout << F[0][n-1] << '\n';
    }
    return 0;
}
