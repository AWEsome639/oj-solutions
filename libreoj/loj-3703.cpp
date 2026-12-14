#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int popcnt(int x) {
    int r = 0;
    while (x) { r += x & 1; x >>= 1; }
    return r;
}

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> cnt(2001, 0);
    for (int i = 0; i < n; i++) {
        int s; scanf("%d", &s);
        cnt[s]++;
    }
    vector<long long> pow2(n + 1);
    pow2[0] = 1;
    for (int i = 1; i <= n; i++) pow2[i] = pow2[i - 1] * 2 % MOD;

    int m;
    scanf("%d", &m);
    while (m--) {
        int c;
        scanf("%d", &c);
        vector<int> pr(c);
        for (int j = 0; j < c; j++) scanf("%d", &pr[j]);
        int full = 1 << c;
        vector<long long> card(full, 0);
        for (int v = 1; v <= 2000; v++) {
            if (!cnt[v]) continue;
            int mask = 0;
            for (int j = 0; j < c; j++)
                if (v % pr[j] == 0) mask |= 1 << j;
            card[mask] += cnt[v];
        }
        for (int j = 0; j < c; j++) {
            for (int mask = 0; mask < full; mask++) {
                if (mask & (1 << j)) card[mask] += card[mask ^ (1 << j)];
            }
        }
        long long ans = 0;
        for (int S = 0; S < full; S++) {
            int comp = full - 1 - S;
            long long g = card[comp];
            long long term = pow2[g];
            if (popcnt(S) & 1) ans = (ans - term + MOD) % MOD;
            else ans = (ans + term) % MOD;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(m (c 2^c + 2000 c)), Memory: O(2^c + n)
