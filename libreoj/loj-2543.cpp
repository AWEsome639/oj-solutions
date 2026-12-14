#include <bits/stdc++.h>
using namespace std;

static const long long MOD = 998244353;

long long modpow(long long a, long long e) {
    long long r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

struct Test {
    int n, m, l, r;
    vector<int> x;
};

int main() {
    int T;
    scanf("%d", &T);
    vector<Test> tests(T);
    int maxN = 0;
    for (int t = 0; t < T; t++) {
        int n, m, l, r;
        scanf("%d %d %d %d", &n, &m, &l, &r);
        vector<int> x(n);
        for (int i = 0; i < n; i++) scanf("%d", &x[i]);
        tests[t] = {n, m, l, r, x};
        maxN = max(maxN, n + m);
    }
    vector<int> fact(maxN + 1);
    fact[0] = 1;
    for (int i = 1; i <= maxN; i++) fact[i] = (int)((long long)fact[i - 1] * i % MOD);

    for (int t = 0; t < T; t++) {
        Test &tc = tests[t];
        int n = tc.n, m = tc.m, l = tc.l, r = tc.r;
        unordered_map<int, int> cnt;
        cnt.reserve(n * 2);
        for (int v : tc.x) cnt[v]++;
        vector<int> a;
        long long prod = 1;
        for (auto &pr : cnt) {
            int v = pr.first, c = pr.second;
            if (v >= l && v <= r) a.push_back(c);
            else prod = prod * fact[c] % MOD;
        }
        sort(a.begin(), a.end());
        long long R = (long long)r - l + 1;
        int p = (int)a.size();
        long long z = R - p;
        int maxA = 0;
        for (int c : a) maxA = max(maxA, c);

        auto cost = [&](long long L) -> long long {
            long long c = 0;
            for (int v : a) if (v < L) c += L - v;
            c += z * L;
            return c;
        };

        long long lo = 0, hi = maxA + m + 1;
        long long L = 0;
        while (lo <= hi) {
            long long mid = (lo + hi) / 2;
            if (cost(mid) <= m) { L = mid; lo = mid + 1; }
            else hi = mid - 1;
        }
        long long used = cost(L);
        long long leftover = m - used;

        int below = 0;
        for (int c : a) if (c < L) below++;
        long long eligible = below + z;

        for (int c : a) {
            if (c >= L) prod = prod * fact[c] % MOD;
        }
        long long base = fact[L];
        long long plus = fact[L + 1];
        long long e = eligible;
        long long rem = leftover;
        prod = prod * modpow(base, e - rem) % MOD;
        prod = prod * modpow(plus, rem) % MOD;

        int N = n + m;
        long long ans = fact[N] * modpow(prod, MOD - 2) % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
// Time: O(sum n log n + maxN), Memory: O(maxN + sum n)
