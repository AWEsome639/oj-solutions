#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;

int mod_pow(int a, long long e) {
    long long r = 1, x = a;
    while (e > 0) {
        if (e & 1) r = r * x % MOD;
        x = x * x % MOD;
        e >>= 1;
    }
    return (int)r;
}

// Returns pref[i] = sum_{j=1}^{i} j^k (mod MOD), for 0 <= i <= L.
vector<int> build_prefix_powers(int L, int k) {
    vector<int> pref(L + 1, 0);
    if (L <= 0) return pref;
    pref[1] = 1;
    if (L == 1) return pref;

    vector<unsigned char> composite(L + 1, 0);
    vector<int> primes;
    primes.reserve(L / 10 + 10);

    for (int i = 2; i <= L; ++i) {
        if (!composite[i]) {
            primes.push_back(i);
            pref[i] = mod_pow(i, k);
        }
        for (int p : primes) {
            long long v = 1LL * i * p;
            if (v > L) break;
            composite[(int)v] = 1;
            pref[(int)v] = (int)(1LL * pref[i] * pref[p] % MOD);
            if (i % p == 0) break;
        }
    }

    for (int i = 2; i <= L; ++i) {
        int s = pref[i - 1] + pref[i];
        if (s >= MOD) s -= MOD;
        pref[i] = s;
    }
    return pref;
}

int lagrange_consecutive(const vector<int>& y, int m, int x) {
    // Points are (1,y[1]), (2,y[2]), ..., (m,y[m]).
    if (x <= m) return y[x];

    vector<int> pre(m + 1);
    pre[0] = 1;
    for (int i = 1; i <= m; ++i) {
        pre[i] = (int)(1LL * pre[i - 1] * (x - i) % MOD);
    }

    vector<int> invfact(m + 1);
    long long fact = 1;
    for (int i = 1; i <= m; ++i) fact = fact * i % MOD;
    invfact[m] = mod_pow((int)fact, MOD - 2);
    for (int i = m; i >= 1; --i) {
        invfact[i - 1] = (int)(1LL * invfact[i] * i % MOD);
    }

    long long ans = 0;
    long long suf = 1;
    for (int i = m; i >= 1; --i) {
        long long numerator = 1LL * pre[i - 1] * suf % MOD;
        long long coef = 1LL * invfact[i - 1] * invfact[m - i] % MOD;
        long long term = 1LL * y[i] * numerator % MOD * coef % MOD;
        if ((m - i) & 1) term = (MOD - term) % MOD;
        ans += term;
        if (ans >= MOD) ans -= MOD;
        suf = suf * (x - i) % MOD;
    }
    return (int)ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }

    int m = k + 3;  // number of interpolation points is m

    long long total = 0;

    if (n <= m) {
        int L = 2 * n - 1;
        vector<int> pref = build_prefix_powers(L, k);

        int f = 0;
        for (int t = 1; t <= n - 1; ++t) {
            int add = pref[2 * t + 1] - pref[t + 1];
            if (add < 0) add += MOD;
            f += add;
            if (f >= MOD) f -= MOD;
        }
        total = f;
    } else {
        int L = 2 * m - 1;
        vector<int> pref = build_prefix_powers(L, k);

        vector<int> y(m + 1);
        y[1] = 0;
        for (int i = 1; i <= m - 1; ++i) {
            int add = pref[2 * i + 1] - pref[i + 1];
            if (add < 0) add += MOD;
            int cur = y[i] + add;
            if (cur >= MOD) cur -= MOD;
            y[i + 1] = cur;
        }

        vector<int>().swap(pref);
        total = lagrange_consecutive(y, m, n);
    }

    int ans = (int)(2LL * (total % MOD) % MOD);
    ans = (int)(1LL * ans * mod_pow(n, MOD - 2) % MOD);
    cout << ans << '\n';
    return 0;
}
