// LibreOJ #6268 分拆数
// f(n) = n 的无序分拆数 p(n)，输出 p(1..n) mod 998244353，n <= 100000。
//
// 推导（自证）：
// 1) 生成函数：一个分拆由每种部件大小 i 的件数 c_i >= 0 唯一确定，
//    该部件贡献 x^{i*c_i}，故 P(x)=sum p(n)x^n = prod_{i>=1} 1/(1-x^i)。
// 2) 取对数：log P = -sum_i log(1-x^i) = sum_i sum_{j>=1} x^{ij}/j；
//    x^m 的系数 = sum_{i|m} 1/(m/i) = (1/m) * sum_{i|m} i = sigma(m)/m。
// 3) 于是 P = exp(F)，F_m = sigma(m)/m。用 NTT + Newton 迭代求形式幂级数 exp，O(n log n)。
// 4) 独立校验（对拍程序里）：Euler 五边形数定理
//    prod(1-x^i) = sum_k (-1)^k x^{k(3k-1)/2}，反卷积得 O(n sqrt n) 递推，
//    与本程序逐项比对全部 n <= 100000。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

static int modpow(ll a, ll e) {
    ll r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

static void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modpow(PRIMITIVE_ROOT, (MOD - 1) / len);
        if (invert) wlen = modpow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            ll w = 1;
            int half = len >> 1;
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + half] % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + half] = y;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        int ninv = modpow(n, MOD - 2);
        for (int& x : a) x = (int)((ll)x * ninv % MOD);
    }
}

// 截断到 limit 项
static vector<int> multiply(const vector<int>& a, const vector<int>& b, int limit) {
    if (a.empty() || b.empty() || limit <= 0) return vector<int>();
    int full = (int)a.size() + (int)b.size() - 1;
    int need = min(full, limit);
    int n = 1;
    while (n < full) n <<= 1;
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n, 0); fb.resize(n, 0);
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < n; ++i) fa[i] = (int)((ll)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize(need);
    return fa;
}

static vector<int> polyInv(const vector<int>& f, int n) {
    vector<int> g(1, modpow(f[0], MOD - 2));
    while ((int)g.size() < n) {
        int m2 = min(2 * (int)g.size(), n);
        vector<int> fcut(f.begin(), f.begin() + min((int)f.size(), m2));
        vector<int> t = multiply(fcut, g, m2);
        t.resize(m2, 0);
        for (int& x : t) x = (x == 0 ? 0 : MOD - x);
        t[0] += 2; if (t[0] >= MOD) t[0] -= MOD;
        g = multiply(g, t, m2);
        g.resize(m2, 0);
    }
    return g;
}

static vector<int> polyDeriv(const vector<int>& f) {
    vector<int> r;
    if (f.size() <= 1) return r;
    r.resize(f.size() - 1);
    for (size_t i = 1; i < f.size(); ++i) r[i - 1] = (int)((ll)f[i] * (int)i % MOD);
    return r;
}

// 求 log(f) 到 n 项，要求 f[0] == 1；inv 为 1..n 的逆元表
static vector<int> polyLog(const vector<int>& f, int n, const vector<int>& inv) {
    vector<int> res(n, 0);
    if (n <= 1) return res;
    vector<int> d = polyDeriv(f);
    vector<int> invf = polyInv(f, n);
    vector<int> t = multiply(d, invf, n - 1);
    t.resize(n - 1, 0);
    for (int i = 0; i < n - 1; ++i) res[i + 1] = (int)((ll)t[i] * inv[i + 1] % MOD);
    return res;
}

static vector<int> polyExp(const vector<int>& f, int n, const vector<int>& inv) {
    vector<int> g(1, 1);
    while ((int)g.size() < n) {
        int m2 = min(2 * (int)g.size(), n);
        vector<int> lg = polyLog(g, m2, inv);
        vector<int> d(m2, 0);
        for (int i = 0; i < m2; ++i) {
            int fi = (i < (int)f.size() ? f[i] : 0);
            int v = fi - lg[i];
            if (v < 0) v += MOD;
            d[i] = v;
        }
        d[0] += 1; if (d[0] >= MOD) d[0] -= MOD;
        g = multiply(g, d, m2);
        g.resize(m2, 0);
    }
    return g;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    if (n <= 0) return 0;          // n = 0 无输出（题面限定正整数，这里显式处理）
    // inv[1..n]
    vector<int> inv(n + 1, 0);
    if (n >= 1) inv[1] = 1;
    for (int i = 2; i <= n; ++i)
        inv[i] = (int)((ll)(MOD - MOD / i) * inv[MOD % i] % MOD);
    // sigma(m) = sum_{d|m} d
    vector<int> sigma(n + 1, 0);
    for (int d = 1; d <= n; ++d)
        for (int m = d; m <= n; m += d) {
            int s = sigma[m] + d;
            if (s >= MOD) s -= MOD;
            sigma[m] = s;
        }
    vector<int> F(n + 1, 0);
    for (int m = 1; m <= n; ++m) F[m] = (int)((ll)sigma[m] * inv[m] % MOD);
    vector<int> p = polyExp(F, n + 1, inv);
    string out;
    out.reserve((size_t)n * 7);
    for (int i = 1; i <= n; ++i) {
        out += to_string(p[i]);
        out += '\n';
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
