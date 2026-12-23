#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    if (!(cin >> s)) return 0;
    cin >> t;

    int n = (int)s.size();
    int m = (int)t.size();

    const int INF = 1000000000;

    vector<array<int, 26>> nextS(n + 1);
    vector<array<int, 26>> nextT(m + 1);

    for (int c = 0; c < 26; ++c) {
        nextS[n][c] = -1;
        nextT[m][c] = -1;
    }

    for (int i = n - 1; i >= 0; --i) {
        nextS[i] = nextS[i + 1];
        nextS[i][s[i] - 'a'] = i;
    }

    for (int i = m - 1; i >= 0; --i) {
        nextT[i] = nextT[i + 1];
        nextT[i][t[i] - 'a'] = i;
    }

    vector<vector<int>> dp(n + 1, vector<int>(m + 1, INF));

    for (int i = n - 1; i >= 0; --i) {
        for (int j = m; j >= 0; --j) {
            int best = INF;

            for (int c = 0; c < 26; ++c) {
                int p = nextS[i][c];
                if (p == -1) continue;

                int q = nextT[j][c];
                if (q == -1) {
                    best = min(best, 1);
                } else if (dp[p + 1][q + 1] != INF) {
                    best = min(best, 1 + dp[p + 1][q + 1]);
                }
            }

            dp[i][j] = best;
        }
    }

    cout << dp[0][0] << '\n';
    return 0;
}
