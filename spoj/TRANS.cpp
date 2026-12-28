#include <bits/stdc++.h>
using namespace std;

const int INF = 1e9;
const int MAXS = 31;
const int MAXM = 51;

int dp[MAXS][MAXM][MAXM];
int f[MAXM][MAXM];

struct BinRule {
    int a, b, c;
};
struct TerRule {
    int a, b, c, d;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        int N, M, U, V;
        cin >> N >> M >> U >> V;
        vector<int> X(N), Y(M);
        for (int i = 0; i < N; ++i) cin >> X[i];
        for (int i = 0; i < M; ++i) cin >> Y[i];
        vector<BinRule> br;
        vector<TerRule> tr;
        for (int i = 0; i < U; ++i) {
            int a, b, c;
            cin >> a >> b >> c;
            br.push_back({a, b, c});
        }
        for (int i = U; i < V; ++i) {
            int a, b, c, d;
            cin >> a >> b >> c >> d;
            tr.push_back({a, b, c, d});
        }

        // init dp
        for (int a = 1; a <= 30; ++a) {
            for (int l = 0; l < M; ++l) {
                for (int r = 0; r < M; ++r) {
                    dp[a][l][r] = INF;
                }
            }
        }
        for (int l = 0; l < M; ++l) {
            dp[Y[l]][l][l] = 0;
        }

        // length 2..M
        for (int len = 2; len <= M; ++len) {
            for (int l = 0; l + len - 1 < M; ++l) {
                int r = l + len - 1;
                // binary
                for (const auto &rule : br) {
                    int a = rule.a, b = rule.b, c = rule.c;
                    for (int mid = l; mid < r; ++mid) {
                        if (dp[b][l][mid] < INF && dp[c][mid+1][r] < INF) {
                            int val = dp[b][l][mid] + dp[c][mid+1][r] + 1;
                            if (val < dp[a][l][r]) dp[a][l][r] = val;
                        }
                    }
                }
                // ternary
                for (const auto &rule : tr) {
                    int a = rule.a, b = rule.b, c = rule.c, d = rule.d;
                    for (int mid1 = l; mid1 <= r-2; ++mid1) {
                        for (int mid2 = mid1+1; mid2 <= r-1; ++mid2) {
                            if (dp[b][l][mid1] < INF && dp[c][mid1+1][mid2] < INF && dp[d][mid2+1][r] < INF) {
                                int val = dp[b][l][mid1] + dp[c][mid1+1][mid2] + dp[d][mid2+1][r] + 1;
                                if (val < dp[a][l][r]) dp[a][l][r] = val;
                            }
                        }
                    }
                }
            }
        }

        // combine X
        for (int i = 0; i <= N; ++i) {
            for (int pos = 0; pos <= M; ++pos) {
                f[i][pos] = INF;
            }
        }
        f[0][0] = 0;
        for (int i = 0; i < N; ++i) {
            for (int pos = 0; pos < M; ++pos) {
                if (f[i][pos] >= INF) continue;
                for (int end = pos; end < M; ++end) {
                    int cost = dp[X[i]][pos][end];
                    if (cost < INF) {
                        int nv = f[i][pos] + cost;
                        if (nv < f[i+1][end+1]) f[i+1][end+1] = nv;
                    }
                }
            }
        }

        int ans = f[N][M];
        if (ans >= INF) cout << -1 << "\n";
        else cout << ans << "\n";
    }
    return 0;
}
