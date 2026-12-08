// LOJ #150 挑战多项式
// G ≡ [ (1 + ln(2 + F - F(0) - exp(∫ 1/√F dt)))^k ]' (mod x^n)
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

static int modpow(int a, ll e) {
    ll r = 1, x = a;
    while (e) { if (e & 1) r = r * x % MOD; x = x * x % MOD; e >>= 1; }
    return (int)r;
}

static void ntt(vector<int>& a, int invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int w = modpow(PRIMITIVE_ROOT, (MOD - 1) / len);
        if (invert) w = modpow(w, MOD - 2);
        for (int i = 0; i < n; i += len) {
            ll cur = 1;
            int half = len >> 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j], v = (int)(cur * a[i + j + half] % MOD);
                int s = u + v; if (s >= MOD) s -= MOD;
                int d = u - v; if (d < 0) d += MOD;
                a[i + j] = s;
                a[i + j + half] = d;
                cur = cur * w % MOD;
            }
        }
    }
    if (invert) {
        int ninv = modpow(n, MOD - 2);
        for (int& x : a) x = (int)((ll)x * ninv % MOD);
    }
}

static vector<int> mul(const vector<int>& a, const vector<int>& b, int need) {
    if (a.empty() || b.empty()) return vector<int>();
    int full = (int)a.size() + (int)b.size() - 1;
    int n = full;
    if (need >= 0 && n > need) n = need;
    if (need == 0) return vector<int>();
    int sz = 1;
    while (sz < full) sz <<= 1;
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(sz); fb.resize(sz);
    ntt(fa, 0); ntt(fb, 0);
    for (int i = 0; i < sz; i++) fa[i] = (int)((ll)fa[i] * fb[i] % MOD);
    ntt(fa, 1);
    fa.resize(n);
    return fa;
}

static vector<int> poly_inv(const vector<int>& a, int n) {
    vector<int> b(1, modpow(a[0], MOD - 2));
    int cur = 1;
    while (cur < n) {
        int m = min(cur * 2, n);
        vector<int> a2(min((int)a.size(), m));
        for (int i = 0; i < (int)a2.size(); i++) a2[i] = a[i];
        vector<int> t = mul(b, b, m);
        t = mul(t, a2, m);
        b.resize(m, 0);
        for (int i = 0; i < m; i++) {
            ll v = ((i < (int)t.size() ? (ll)t[i] : 0LL) - 2LL * b[i]) % MOD;
            if (v < 0) v += MOD;
            b[i] = (int)((MOD - v) % MOD);
        }
        cur = m;
    }
    b.resize(n);
    return b;
}

static vector<int> poly_derivative(const vector<int>& a) {
    if (a.size() <= 1) return vector<int>();
    vector<int> r(a.size() - 1);
    for (int i = 1; i < (int)a.size(); i++) r[i - 1] = (int)((ll)a[i] * i % MOD);
    return r;
}

static vector<int> poly_integral(const vector<int>& a, int n) {
    vector<int> r(n, 0);
    vector<int> inv(n + 1, 0);
    if (n >= 1) inv[1] = 1;
    for (int i = 2; i <= n; i++) inv[i] = (int)((ll)(MOD - MOD / i) * inv[MOD % i] % MOD);
    for (int i = 1; i < n && i - 1 < (int)a.size(); i++) r[i] = (int)((ll)a[i - 1] * inv[i] % MOD);
    return r;
}

static vector<int> poly_log(const vector<int>& a, int n) {
    vector<int> da = poly_derivative(a);
    vector<int> ia = poly_inv(a, n);
    vector<int> t = mul(da, ia, n - 1);
    return poly_integral(t, n);
}

static vector<int> poly_exp(const vector<int>& a, int n) {
    vector<int> b(1, 1);
    int cur = 1;
    while (cur < n) {
        int m = min(cur * 2, n);
        vector<int> lb = poly_log(b, m);
        vector<int> t(m, 0);
        for (int i = 0; i < m; i++) {
            int av = i < (int)a.size() ? a[i] : 0;
            int lv = i < (int)lb.size() ? lb[i] : 0;
            int v = av - lv; if (v < 0) v += MOD;
            t[i] = v;
        }
        t[0] = (t[0] + 1) % MOD;
        b = mul(b, t, m);
        b.resize(m);
        cur = m;
    }
    return b;
}

// 求 1/sqrt(a) 到长度 n，常数项由 c0 指定（sqrt(a0) 的一个具体平方根）
static vector<int> poly_invsqrt(const vector<int>& a, int n, int c0) {
    int i0 = modpow(c0, MOD - 2);
    vector<int> b(1, i0);
    int cur = 1;
    const int inv2 = (MOD + 1) / 2;
    while (cur < n) {
        int m = min(cur * 2, n);
        vector<int> b2 = mul(b, b, m);
        vector<int> a2(min((int)a.size(), m));
        for (int i = 0; i < (int)a2.size(); i++) a2[i] = a[i];
        vector<int> t = mul(a2, b2, m);
        vector<int> u(m, 0);
        for (int i = 0; i < m; i++) {
            int tv = i < (int)t.size() ? t[i] : 0;
            int v = (i == 0 ? 3 : 0) - tv;
            if (v < 0) v += MOD;
            u[i] = v;
        }
        b = mul(b, u, m);
        b.resize(m);
        for (int i = 0; i < m; i++) b[i] = (int)((ll)b[i] * inv2 % MOD);
        cur = m;
    }
    return b;
}

// 模 998244353 的平方根（Tonelli-Shanks）
static int sqrt_mod(int a) {
    if (a == 0) return 0;
    if (modpow(a, (MOD - 1) / 2) != 1) return -1;
    int q = MOD - 1, s = 0;
    while ((q & 1) == 0) { q >>= 1; s++; }
    int z = 2;
    while (modpow(z, (MOD - 1) / 2) != MOD - 1) z++;
    ll c = modpow(z, q), x = modpow(a, (q + 1) / 2), t = modpow(a, q);
    int m = s;
    while (t != 1) {
        int i = 0;
        ll tt = t;
        while (tt != 1) { tt = tt * tt % MOD; i++; }
        ll b = c;
        for (int j = 0; j < m - i - 1; j++) b = b * b % MOD;
        x = x * b % MOD;
        c = b * b % MOD;
        t = t * c % MOD;
        m = i;
    }
    return (int)x;
}

int main() {
    int n;
    ll k;
    if (scanf("%d %lld", &n, &k) != 2) return 0;
    vector<int> F(n + 1);
    for (int i = 0; i <= n; i++) scanf("%d", &F[i]);
    int F0 = F[0];
    int r = sqrt_mod(F0);
    // 常数项取两个平方根中较小者
    int c0 = min(r, MOD - r);
    // 1/sqrt(F) 到长度 n
    vector<int> isq = poly_invsqrt(F, n, c0);
    // 积分到长度 n+1
    vector<int> Gint = poly_integral(isq, n + 1);
    // exp
    vector<int> E = poly_exp(Gint, n + 1);
    // H = 2 + F - F0 - E
    vector<int> H(n + 1, 0);
    H[0] = 1;   // 2 + F0 - F0 - 1
    for (int i = 1; i <= n; i++) {
        int v = F[i] - E[i];
        if (v < 0) v += MOD;
        H[i] = v;
    }
    // B = 1 + ln H
    vector<int> L = poly_log(H, n + 1);
    vector<int> B(n + 1, 0);
    B[0] = 1;
    for (int i = 1; i <= n; i++) B[i] = L[i];
    // A = B^k
    vector<int> A(n + 1, 0);
    if (k == 0) {
        A[0] = 1;
    } else {
        vector<int> LB = poly_log(B, n + 1);
        ll kk = k % MOD;
        for (int i = 0; i <= n; i++) LB[i] = (int)((ll)LB[i] * kk % MOD);
        A = poly_exp(LB, n + 1);
    }
    // 导数，输出前 n 项
    for (int i = 0; i < n; i++) {
        int v = (int)((ll)A[i + 1] * (i + 1) % MOD);
        if (i) printf(" ");
        printf("%d", v);
    }
    printf("\n");
    return 0;
}
