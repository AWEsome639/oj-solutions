// UOJ #473 【CTS2019】珍珠
// 标准 IO，非交互，非 SPJ。答案对 998244353 取模。
//
// 记 cnt_c 为颜色 c 的出现次数。可凑出的瓶子数 = sum_c floor(cnt_c/2)
//   = (n - #odd)/2 ，其中 #odd = 出现次数为奇数的颜色种数。
// 故「至少 m 个瓶子」 <=> #odd <= k := n - 2m 。
// k < 0 => 答案 0 ； k >= min(n,D) => 所有 D^n 个序列合法。
//
// 计数：A(w) = sum_j N_j w^j = 2^{-D} sum_t C(D,t) (2t-D)^n (1+w)^t (1-w)^{D-t}，
// 其中 N_j 为恰有 j 种奇数色的序列数。答案是前缀和 W = [w^k] A(w)/(1-w)。
// 令 z=(1+w)/(1-w), U(z)=sum_t u_t z^t, u_t=C(D,t)(2t-D)^n ，
// 则 A(w) = 2^{-D}(1-w)^D U(z) ，从而 A(w)/(1-w) = 2^{-D} U(z)(1-w)^{D-1}。
// 取 z=1+2y、w=y/(1+y) 后作 Lagrange 反演（[w^k]G(y) = (1/k)[y^{k-1}]G'(y)(1+y)^k）：
//   W = 2^{-D}/k * [y^{k-1}] ( H'(y)(1+y)^k ),  H(y)=U(1+2y)(1+y)^{1-D}
//   H'(y)(1+y)^k = (d/dy U(1+2y))(1+y)^{k+1-D} + (1-D) U(1+2y)(1+y)^{k-D}
// U(1+2y) 的系数用一次 NTT（Taylor 平移 = 卷积）求出；两处 (1+y)^e (e<=0) 用递推。
// 复杂度 O(D log D + D log n)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>
#include <algorithm>

typedef long long ll;
static const int MOD = 998244353;

static int modpow(ll b, ll e) {
    b %= MOD;
    if (b < 0) b += MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

static int inv_mod(int x) { return modpow((ll)x, MOD - 2); }

static void ntt(std::vector<int>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int w0 = modpow(3, (MOD - 1) / len);
        if (invert) w0 = inv_mod(w0);
        for (int i = 0; i < n; i += len) {
            ll w = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j];
                int v = (int)(w * a[i + j + len / 2] % MOD);
                int x = u + v;
                if (x >= MOD) x -= MOD;
                int y = u - v;
                if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + len / 2] = y;
                w = w * w0 % MOD;
            }
        }
    }
    if (invert) {
        int ni = inv_mod(n);
        for (int i = 0; i < n; i++) a[i] = (int)((ll)a[i] * ni % MOD);
    }
}

static std::vector<int> convolve(const std::vector<int>& a, const std::vector<int>& b) {
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;
    std::vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n);
    fb.resize(n);
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < n; i++) fa[i] = (int)((ll)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize(need);
    return fa;
}

// (1+y)^e 的前 cnt 个系数, e <= 0
static std::vector<int> binom_series(ll e, int cnt) {
    std::vector<int> r((size_t)(cnt > 0 ? cnt : 0));
    if (cnt <= 0) return r;
    r[0] = 1;
    for (int j = 1; j < cnt; j++) {
        ll v = ((e - (ll)(j - 1)) % MOD + MOD) % MOD;
        r[j] = (int)((ll)r[j - 1] * v % MOD * inv_mod(j) % MOD);
    }
    return r;
}

int main() {
    ll Dll = 0, n = 0, m = 0;
    if (scanf("%lld %lld %lld", &Dll, &n, &m) != 3) return 0;
    int D = (int)Dll;
    ll k = n - 2 * m;
    if (k < 0) { printf("0\n"); return 0; }
    if (k >= (ll)D || k >= n) { printf("%d\n", modpow(D, n)); return 0; }

    std::vector<int> fact((size_t)D + 1), invfact((size_t)D + 1);
    fact[0] = 1;
    for (int i = 1; i <= D; i++) fact[i] = (int)((ll)fact[i - 1] * i % MOD);
    invfact[D] = inv_mod(fact[D]);
    for (int i = D; i >= 1; i--) invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);

    // u_t = C(D,t) * (2t-D)^n
    std::vector<int> u((size_t)D + 1);
    for (int t = 0; t <= D; t++) {
        int bt = (int)(((2LL * t - D) % MOD + MOD) % MOD);
        int c = (int)((ll)fact[D] * invfact[t] % MOD * invfact[D - t] % MOD);
        u[t] = (int)((ll)c * modpow(bt, n) % MOD);
    }
    int inv2D = inv_mod(modpow(2, D));

    if (k == 0) {
        ll s = 0;
        for (int t = 0; t <= D; t++) s += u[t];
        printf("%d\n", (int)(s % MOD * inv2D % MOD));
        return 0;
    }

    // c_j = [y^j] U(1+2y) = 2^j/j! * sum_{t>=j} u_t t!/(t-j)!
    std::vector<int> A((size_t)D + 1), revA((size_t)D + 1);
    for (int t = 0; t <= D; t++) A[t] = (int)((ll)u[t] * fact[t] % MOD);
    for (int i = 0; i <= D; i++) revA[i] = A[D - i];
    std::vector<int> conv = convolve(revA, invfact);
    std::vector<int> c((size_t)D + 1);
    int pw = 1;
    for (int j = 0; j <= D; j++) {
        int S = conv[D - j];
        c[j] = (int)((ll)pw * invfact[j] % MOD * S % MOD);
        pw = (int)((ll)pw * 2 % MOD);
    }

    int kk = (int)k;                       // 1 <= kk <= D-1
    std::vector<int> S1 = binom_series(k + 1 - D, kk);   // (1+y)^{k+1-D}
    std::vector<int> S2 = binom_series(k - D, kk);       // (1+y)^{k-D}

    ll t1 = 0, t2 = 0;
    int lim1 = std::min(D, kk - 1);
    for (int j = 0; j <= lim1; j++) t1 += (ll)c[j] * S2[(size_t)(kk - 1 - j)] % MOD;
    int lim2 = std::min(D - 1, kk - 1);
    for (int j = 0; j <= lim2; j++)
        t2 += (ll)(j + 1) * c[(size_t)(j + 1)] % MOD * S1[(size_t)(kk - 1 - j)] % MOD;
    t1 %= MOD;
    t2 %= MOD;
    ll one_minus_D = ((1LL - D) % MOD + MOD) % MOD;
    ll val = (t2 + one_minus_D * t1) % MOD;
    val = val * inv2D % MOD * inv_mod(kk) % MOD;
    printf("%d\n", (int)val);
    return 0;
}
