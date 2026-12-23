#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<string> g(n);
    for (int i = 0; i < n; ++i) cin >> g[i];

    const int K = 26;
    const int INF = 1000000000;

    // One column: only vertical adjacency matters.
    if (m == 1) {
        int dp[26], ndp[26];
        int c0 = g[0][0] - 'a';
        for (int c = 0; c < K; ++c) dp[c] = (c0 != c);

        for (int i = 1; i < n; ++i) {
            int cur = g[i][0] - 'a';
            for (int c = 0; c < K; ++c) {
                int best = INF;
                for (int p = 0; p < K; ++p) {
                    if (p != c && dp[p] < best) best = dp[p];
                }
                ndp[c] = best + (cur != c);
            }
            for (int c = 0; c < K; ++c) dp[c] = ndp[c];
        }

        int ans = INF;
        for (int c = 0; c < K; ++c) ans = min(ans, dp[c]);
        cout << ans << '\n';
        return 0;
    }

    // State (a,b): even columns use a, odd columns use b.
    int dp[26][26], ndp[26][26];

    for (int i = 0; i < n; ++i) {
        int evenCnt[26] = {0}, oddCnt[26] = {0};
        for (int j = 0; j < m; ++j) {
            int c = g[i][j] - 'a';
            if (j % 2 == 0) ++evenCnt[c];
            else ++oddCnt[c];
        }

        int ec = (m + 1) / 2;
        int oc = m / 2;
        int cost[26][26];

        for (int a = 0; a < K; ++a) {
            for (int b = 0; b < K; ++b) {
                if (a == b) {
                    cost[a][b] = INF;
                } else {
                    cost[a][b] = (ec - evenCnt[a]) + (oc - oddCnt[b]);
                }
            }
        }

        if (i == 0) {
            for (int a = 0; a < K; ++a)
                for (int b = 0; b < K; ++b)
                    dp[a][b] = cost[a][b];
            continue;
        }

        // For each previous odd-column color, keep the two smallest costs.
        int colMin1[26], colMin2[26], colArg1[26], colArg2[26];
        for (int b = 0; b < K; ++b) {
            colMin1[b] = colMin2[b] = INF;
            colArg1[b] = colArg2[b] = -1;
            for (int a = 0; a < K; ++a) {
                int v = dp[a][b];
                if (v < colMin1[b]) {
                    colMin2[b] = colMin1[b];
                    colArg2[b] = colArg1[b];
                    colMin1[b] = v;
                    colArg1[b] = a;
                } else if (v < colMin2[b]) {
                    colMin2[b] = v;
                    colArg2[b] = a;
                }
            }
        }

        // ex[a][b] = minimum dp[x][b] over x != a.
        int ex[26][26], exArg[26][26];
        for (int a = 0; a < K; ++a) {
            for (int b = 0; b < K; ++b) {
                if (colArg1[b] != a) {
                    ex[a][b] = colMin1[b];
                    exArg[a][b] = colArg1[b];
                } else {
                    ex[a][b] = colMin2[b];
                    exArg[a][b] = colArg2[b];
                }
            }
        }

        for (int a = 0; a < K; ++a) {
            // For fixed a, keep the two smallest ex[a][b] values.
            int rowMin1 = INF, rowMin2 = INF, rowArg1 = -1, rowArg2 = -1;
            for (int b = 0; b < K; ++b) {
                int v = ex[a][b];
                if (v < rowMin1) {
                    rowMin2 = rowMin1;
                    rowArg2 = rowArg1;
                    rowMin1 = v;
                    rowArg1 = b;
                } else if (v < rowMin2) {
                    rowMin2 = v;
                    rowArg2 = b;
                }
            }

            for (int b = 0; b < K; ++b) {
                int best, prevOdd;
                if (rowArg1 != b) {
                    best = rowMin1;
                    prevOdd = rowArg1;
                } else {
                    best = rowMin2;
                    prevOdd = rowArg2;
                }

                int prevEven = -1;
                if (prevOdd != -1) prevEven = exArg[a][prevOdd];

                int val = cost[a][b];
                if (best >= INF || val >= INF || prevEven == -1) {
                    ndp[a][b] = INF;
                } else {
                    ndp[a][b] = best + val;
                }
            }
        }

        for (int a = 0; a < K; ++a)
            for (int b = 0; b < K; ++b)
                dp[a][b] = ndp[a][b];
    }

    int ans = INF;
    for (int a = 0; a < K; ++a)
        for (int b = 0; b < K; ++b)
            ans = min(ans, dp[a][b]);

    cout << ans << '\n';
    return 0;
}
