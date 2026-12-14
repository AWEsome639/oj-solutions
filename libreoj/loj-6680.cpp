#include <bits/stdc++.h>
using namespace std;

const int MOD = 998244353;

int n;
vector<int> g, lp, pe, rest, expv;
vector<int> diff;

int main() {
    scanf("%d", &n);
    g.assign(n + 1, 0);
    lp.assign(n + 1, 0);
    pe.assign(n + 1, 0);
    rest.assign(n + 1, 0);
    expv.assign(n + 1, 0);
    vector<int> primes;
    g[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (lp[i] == 0) {
            lp[i] = i;
            pe[i] = i;
            rest[i] = 1;
            expv[i] = 1;
            g[i] = (i ^ 1) % MOD;
            primes.push_back(i);
        }
        for (int p : primes) {
            long long v = (long long)i * p;
            if (v > n) break;
            lp[v] = p;
            if (p == lp[i]) {
                pe[v] = pe[i] * p;
                rest[v] = rest[i];
                expv[v] = expv[i] + 1;
                g[v] = (int)((long long)g[rest[i]] * ((p ^ expv[v]) % MOD) % MOD);
                break;
            } else {
                pe[v] = p;
                rest[v] = i;
                expv[v] = 1;
                g[v] = (int)((long long)g[i] * ((p ^ 1) % MOD) % MOD);
            }
        }
    }

    diff.assign(n + 2, 0);
    for (int i = 1; i <= n; i++) {
        int gi = g[i];
        if (gi == 0) continue;
        for (int q = 1; (long long)i * q <= n; q++) {
            int l = i * q;
            int r = min(i * (q + 1) - 1, n);
            long long add = (long long)gi * q % MOD * q % MOD;
            diff[l] += (int)add;
            if (diff[l] >= MOD) diff[l] -= MOD;
            diff[r + 1] -= (int)add;
            if (diff[r + 1] < 0) diff[r + 1] += MOD;
        }
    }

    long long cur = 0;
    int ans = 0;
    for (int x = 1; x <= n; x++) {
        cur += diff[x];
        cur %= MOD;
        ans ^= (int)cur;
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
