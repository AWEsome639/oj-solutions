#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    int T;
    scanf("%d", &T);
    int b;
    scanf("%d", &b);
    while (T--) {
        string n;
        cin >> n;
        int L = (int)n.size();
        vector<int> dig(L);
        for (int i = 0; i < L; ++i) dig[i] = n[i] - '0';

        vector<long long> rep(L + 1, 0), pw(L + 1, 1);
        for (int i = 1; i <= L; ++i) pw[i] = pw[i-1] * b % MOD;
        for (int j = 1; j <= L; ++j) rep[j] = (rep[j-1] + pw[j-1]) % MOD;

        long long ans = 0;
        for (int t = 1; t < b; ++t) {
            // dp[tight][j] = (count, sum of values)
            vector<vector<long long> > cnt(2, vector<long long>(L+1, 0));
            vector<vector<long long> > sum(2, vector<long long>(L+1, 0));
            cnt[1][0] = 1;
            for (int pos = 0; pos < L; ++pos) {
                vector<vector<long long> > ncnt(2, vector<long long>(L+1, 0));
                vector<vector<long long> > nsum(2, vector<long long>(L+1, 0));
                for (int tight = 0; tight < 2; ++tight) {
                    int limit = tight ? dig[pos] : b - 1;
                    for (int j = 0; j <= pos; ++j) {
                        if (cnt[tight][j] == 0) continue;
                        long long c = cnt[tight][j];
                        long long s = sum[tight][j];
                        for (int d = 0; d <= limit; ++d) {
                            int nt = (tight && d == limit) ? 1 : 0;
                            int nj = j + (d >= t);
                            ncnt[nt][nj] = (ncnt[nt][nj] + c) % MOD;
                            nsum[nt][nj] = (nsum[nt][nj] + (b * s + d * c) % MOD) % MOD;
                        }
                    }
                }
                cnt.swap(ncnt); sum.swap(nsum);
            }
            for (int j = 1; j <= L; ++j) {
                long long s = (sum[0][j] + sum[1][j]) % MOD;
                ans = (ans + rep[j] * s) % MOD;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(b * L^2 * b), Memory: O(L^2)
