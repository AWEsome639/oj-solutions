#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<long long> a(N), b(N);
        for (int i = 0; i < N; i++) cin >> a[i] >> b[i];
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        const long long INF = (long long)4e18;
        vector<long long> dp(N + 1, INF);
        dp[0] = 0;
        for (int i = 1; i <= N; i++) {
            for (int len = 1; len <= 3 && len <= i; len++) {
                int s = i - len;
                if (dp[s] >= INF / 2) continue;
                int perm[3] = {0, 1, 2};
                long long best = INF;
                // iterate all permutations of len elements
                sort(perm, perm + len);
                do {
                    long long cost = 0;
                    bool ok = true;
                    for (int t = 0; t < len; t++) {
                        long long av = a[s + t];
                        long long bv = b[s + perm[t]];
                        if (av == bv) { ok = false; break; }
                        cost += llabs(av - bv);
                    }
                    if (ok && cost < best) best = cost;
                } while (next_permutation(perm, perm + len));
                if (best < INF && dp[s] + best < dp[i]) dp[i] = dp[s] + best;
            }
        }
        cout << dp[N] << "\n";
    }
    return 0;
}
