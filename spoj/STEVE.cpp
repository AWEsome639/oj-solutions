#include <bits/stdc++.h>
using namespace std;

int f[105];
int memo[105][105];
int n, m;

int solve(int b, int p, int q) {
    if (b == 0) return 0;
    if (memo[b][p] != -1) return memo[b][p];
    int best = 0;
    int lim = min(m, b);
    for (int x = 1; x <= lim; ++x) {
        if (x == b) {
            // current eats p+x, opponent gets q back, opponent starts next round
            int cur = (p + x) + (q - f[q]);
            best = max(best, cur);
        } else {
            // opponent's turn with box b-x, opponent pile q, current pile p+x
            int opp = solve(b - x, q, p + x);
            int cur = (b + p + q) - opp; // total k = b+p+q
            best = max(best, cur);
        }
    }
    return memo[b][p] = best;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while (t--) {
        cin >> n >> m;
        f[0] = 0;
        for (int k = 1; k <= n; ++k) {
            memset(memo, -1, sizeof(memo));
            f[k] = solve(k, 0, 0);
        }
        cout << f[n] << "\n";
    }
    return 0;
}
