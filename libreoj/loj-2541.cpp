#include <bits/stdc++.h>
using namespace std;

/* Hunter kill.
   Inclusion-exclusion over the hunters other than number 1: the probability
   that every hunter of a set S dies before hunter 1 is w1/(w1+wS), so

       answer = sum_S (-1)^|S| * w1 / (w1 + wS).

   Grouping the subsets by wS gives the coefficients of prod_{i>=2}(1-x^{w_i}),
   which is built with a divide and conquer NTT truncated at the total weight. */

static const long long MOD = 998244353;
static const long long G = 3;

long long pw(long long a, long long e) {
    long long r = 1;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}

void ntt(vector<long long>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        long long w = pw(G, (MOD - 1) / len);
        if (invert) w = pw(w, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long cur = 1;
            for (int j = 0; j < len / 2; ++j) {
                long long u = a[i + j];
                long long v = a[i + j + len / 2] * cur % MOD;
                a[i + j] = (u + v) % MOD;
                a[i + j + len / 2] = (u - v + MOD) % MOD;
                cur = cur * w % MOD;
            }
        }
    }
    if (invert) {
        long long invn = pw(n, MOD - 2);
        for (int i = 0; i < n; ++i) a[i] = a[i] * invn % MOD;
    }
}

vector<long long> multiplyTrunc(const vector<long long>& a, const vector<long long>& b, int limit) {
    if (a.empty() || b.empty()) return vector<long long>();
    if ((int)a.size() * (int)b.size() <= 256) {
        vector<long long> c(min(limit, (int)a.size() + (int)b.size() - 1), 0);
        for (size_t i = 0; i < a.size(); ++i) {
            if (!a[i]) continue;
            for (size_t j = 0; j < b.size() && (int)(i + j) < limit; ++j)
                c[i + j] = (c[i + j] + a[i] * b[j]) % MOD;
        }
        return c;
    }
    int need = min(limit, (int)a.size() + (int)b.size() - 1);
    int sz = 1;
    while (sz < (int)a.size() + (int)b.size() - 1) sz <<= 1;
    vector<long long> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(sz); fb.resize(sz);
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < sz; ++i) fa[i] = fa[i] * fb[i] % MOD;
    ntt(fa, true);
    fa.resize(need);
    return fa;
}

int Wtot;
vector<vector<long long> > polys;

vector<long long> solve(int l, int r) {
    if (l > r) return vector<long long>{1};
    if (l == r) return polys[l];
    int mid = (l + r) >> 1;
    vector<long long> a = solve(l, mid);
    vector<long long> b = solve(mid + 1, r);
    return multiplyTrunc(a, b, Wtot + 1);
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> w(n + 1);
    long long w1 = 0;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &w[i]);
        if (i == 1) w1 = w[i];
    }
    Wtot = 0;
    for (int i = 2; i <= n; ++i) Wtot += w[i];
    /* equal weights can be grouped: (1-x^v)^c has binomial coefficients */
    {
        vector<int> cnt(Wtot + 2, 0);
        for (int i = 2; i <= n; ++i) cnt[w[i]]++;
        vector<long long> invk;
        invk.assign(n + 2, 1);
        for (int i = 2; i <= n + 1; ++i) invk[i] = (MOD - (MOD / i) * invk[MOD % i] % MOD) % MOD;
        for (int v = 1; v <= Wtot; ++v) {
            if (!cnt[v]) continue;
            int c = cnt[v];
            int K = min(c, Wtot / v);
            vector<long long> f((long long)K * v + 1, 0);
            long long comb = 1;             /* C(c,k) */
            for (int k = 0; k <= K; ++k) {
                if (k > 0) comb = comb * ((c - k + 1) % MOD) % MOD * invk[k] % MOD;
                f[(long long)k * v] = (k & 1) ? (MOD - comb) % MOD : comb;
            }
            polys.push_back(f);
        }
    }

    vector<long long> poly;
    if (polys.empty()) poly = vector<long long>{1};
    else poly = solve(0, (int)polys.size() - 1);

    /* precompute inverses of 1..w1+Wtot */
    int R = (int)(w1 + Wtot);
    vector<long long> inv(R + 2);
    inv[1] = 1;
    for (int i = 2; i <= R + 1; ++i)
        inv[i] = (MOD - (MOD / i) * inv[MOD % i] % MOD) % MOD;

    long long ans = 0;
    for (int t = 0; t < (int)poly.size(); ++t) {
        if (!poly[t]) continue;
        long long term = poly[t] * (w1 % MOD) % MOD * inv[(int)w1 + t] % MOD;
        ans = (ans + term) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
