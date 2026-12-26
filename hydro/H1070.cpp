#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
using i128 = __int128_t;
static const int OFFSET = 1;
static const int LIM = 50000000;
static const int SZ = LIM + OFFSET;
static const int PMAX = 6002268 + OFFSET;
static const int MOD = 1000000007;
static bool vis[SZ];
static int f[SZ];
static int prime[PMAX], p6arr[PMAX], cnt_prime;

static constexpr i128 pow6(int k) {
    k = (1LL * k * k) % MOD;
    return (i128)k * k * k % MOD;
}

static void init_prime() {
    f[1] = 1;
    for (int i = 2; i <= LIM; ++i) {
        if (!vis[i]) {
            int np = ++cnt_prime;
            prime[np] = i;
            p6arr[np] = (int)pow6(i);
            f[i] = p6arr[np] - 1;
        }
        for (int j = 1; j <= cnt_prime && i * prime[j] <= LIM; ++j) {
            vis[i * prime[j]] = 1;
            f[i * prime[j]] = (int)(1LL * f[i] * p6arr[j] % MOD);
            if (f[i * prime[j]] >= MOD) f[i * prime[j]] -= MOD;
            if (i % prime[j] == 0) break;
            if ((f[i * prime[j]] -= f[i]) < 0) f[i * prime[j]] += MOD;
        }
    }
    for (int i = 2; i <= LIM; ++i) {
        if ((f[i] += f[i - 1]) >= MOD) f[i] -= MOD;
    }
}

static inline int sum6(int n) {
    long long a = n;
    long long b = a + 1;
    if (b >= MOD) b -= MOD;
    long long c = (2 * a + 1) % MOD;
    long long a2 = a * a % MOD;
    long long a3 = a2 * a % MOD;
    long long a4 = a2 * a2 % MOD;
    long long poly = (3 * a4 + 6 * a3 - 3 * a + 1) % MOD;
    if (poly < 0) poly += MOD;
    long long res = a * b % MOD * c % MOD * poly % MOD;
    static const long long inv42 = 23809524LL;
    return (int)(res * inv42 % MOD);
}

static unordered_map<int, int> memoS;

static int getS(int n) {
    if (n <= LIM) return f[n];
    auto it = memoS.find(n);
    if (it != memoS.end()) return it->second;
    long long res = sum6(n);
    for (int l = 2, r; l <= n; l = r + 1) {
        int q = n / l;
        r = n / q;
        int sq = (q <= LIM) ? f[q] : getS(q);
        long long sub = 1LL * (r - l + 1) * sq % MOD;
        res -= sub;
        if (res < 0) res += MOD;
    }
    int ans = (int)res;
    memoS[n] = ans;
    return ans;
}

static inline int F(int x, int d, int r, int e, int a, int m) {
    return (int)((i128)(d / x) * (r / x) * (e / x) * (a / x) % MOD * (m / x) % MOD);
}

int main() {
    init_prime();
    memoS.reserve(8192);
    memoS.max_load_factor(0.7f);
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int d, r, e, a, m;
        cin >> d >> r >> e >> a >> m;
        int _m = min(min(min(d, r), min(e, a)), m);
        // prefill large prefix values for each limit
        getS(d); getS(r); getS(e); getS(a); getS(m);
        long long ans = 0;
        int prev = 0;
        for (int l = 1, _r; l <= _m; l = _r + 1) {
            int qd = d / l, qr = r / l, qe = e / l, qa = a / l, qm = m / l;
            _r = min(min(d / qd, r / qr), min(min(e / qe, a / qa), m / qm));
            int sr = (_r <= LIM) ? f[_r] : getS(_r);
            int diff = sr - prev;
            if (diff < 0) diff += MOD;
            long long prod = (long long)qd * qr % MOD;
            prod = prod * qe % MOD;
            prod = prod * qa % MOD;
            prod = prod * qm % MOD;
            ans += (long long)diff * prod % MOD;
            if (ans >= MOD) ans -= MOD;
            prev = sr;
        }
        cout << (int)(ans % MOD) << '\n';
    }
    return 0;
}
