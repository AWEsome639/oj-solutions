#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;
const int MAXM = 205;
const int MAXK = 205;

static int dp[2][MAXM][MAXK];
static int f[2][MAXM][MAXK];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, K;
    if (!(cin >> n >> m >> K)) return 0;

    string A, B;
    cin >> A >> B;

    int prev = 0, cur = 1;
    dp[prev][0][0] = 1;

    for (int i = 1; i <= n; ++i) {
        memset(dp[cur], 0, sizeof(dp[cur]));
        memset(f[cur], 0, sizeof(f[cur]));
        dp[cur][0][0] = 1;

        int maxj = min(i, m);

        for (int j = 1; j <= maxj; ++j) {
            int maxs = min(j, K);

            for (int s = 1; s <= maxs; ++s) {
                int val = 0;

                if (A[i - 1] == B[j - 1]) {
                    val = dp[prev][j - 1][s - 1];
                    val += f[prev][j - 1][s];
                    if (val >= MOD) val -= MOD;
                    f[cur][j][s] = val;
                }

                int total = dp[prev][j][s] + val;
                if (total >= MOD) total -= MOD;
                dp[cur][j][s] = total;
            }
        }

        swap(prev, cur);
    }

    cout << dp[prev][m][K] << '\n';
    return 0;
}
