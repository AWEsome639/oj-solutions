// UOJ #500 任意基DFT
// 题意: 求 f(q_i) mod 998244353 的异或和, q_i = q_{i-1}*qx + qy (i=1..Q)
// 关键: LCG 可解成 q_i = A * r^i + B  (r = qx, A = q0 + qy/(r-1), B = -qy/(r-1))
//       => f(q_i) = g(r^i), 其中 g(x) = f(Ax + B)
//   1) Taylor 平移 h(x) = f(x+B)          —— 一次卷积 O(n log n)
//   2) 缩放     g_i = h_i * A^i
//   3) chirp-z（Bluestein）在几何级数 r^i 上求值 —— 一次卷积 O((n+Q) log n)
// 总复杂度 O((n+Q) log(n+Q)); n<=2.5e5, Q<=1e6, p=998244353
#include <cstdio>
#include <cstring>
#include <vector>

typedef long long ll;
typedef unsigned long long u64;

static const int MOD = 998244353;
static const int G = 3;

static ll modpow(ll a, ll e) {
    ll r = 1 % MOD;
    a %= MOD;
    while (e > 0) {
        if (e & 1) r = (ll)((u64)r * (u64)a % (u64)MOD);
        a = (ll)((u64)a * (u64)a % (u64)MOD);
        e >>= 1;
    }
    return r;
}

// 原地 NTT（按级预计算旋转因子）
static std::vector<int> ws;
static void ntt(std::vector<int> &a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) { int t = a[i]; a[i] = a[j]; a[j] = t; }
    }
    for (int len = 2; len <= n; len <<= 1) {
        const int half = len >> 1;
        ll wlen = modpow(G, (MOD - 1) / len);
        if (invert) wlen = modpow(wlen, MOD - 2);
        ws.assign((size_t)half, 1);
        for (int j = 1; j < half; ++j) ws[(size_t)j] = (int)((u64)ws[(size_t)j - 1] * (u64)wlen % (u64)MOD);
        for (int i = 0; i < n; i += len) {
            int *p = a.data() + i;
            for (int j = 0; j < half; ++j) {
                int u = p[j];
                int v = (int)((u64)p[j + half] * (u64)ws[(size_t)j] % (u64)MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                p[j] = x;
                p[j + half] = y;
            }
        }
    }
    if (invert) {
        ll inv_n = modpow(n, MOD - 2);
        for (int i = 0; i < n; ++i) a[i] = (int)((u64)a[i] * (u64)inv_n % (u64)MOD);
    }
}

static std::vector<int> convolve(const std::vector<int> &A, const std::vector<int> &B) {
    int need = (int)A.size() + (int)B.size() - 1;
    int L = 1;
    while (L < need) L <<= 1;
    std::vector<int> fa((size_t)L, 0), fb((size_t)L, 0);
    for (size_t i = 0; i < A.size(); ++i) fa[i] = A[i];
    for (size_t i = 0; i < B.size(); ++i) fb[i] = B[i];
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < L; ++i) fa[i] = (int)((u64)fa[i] * (u64)fb[i] % (u64)MOD);
    ntt(fa, true);
    fa.resize((size_t)need);
    return fa;
}

// ---- 快速输入 ----
namespace io {
static const int BUFS = 1 << 16;
static char buf[BUFS];
static int pos = 0, len = 0;
inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, BUFS, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return buf[pos++];
}
inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    out = (int)(neg ? -x : x);
    return true;
}
} // namespace io

int main() {
    int n = 0, Q = 0;
    if (!io::readInt(n)) return 0;
    io::readInt(Q);
    if (n < 0) n = 0;
    if (Q < 0) Q = 0;
    if (Q == 0) { std::printf("0\n"); return 0; }

    std::vector<int> a((size_t)n + 1);
    for (int i = 0; i <= n; ++i) { int x = 0; io::readInt(x); a[i] = (x % MOD + MOD) % MOD; }
    int q0 = 0, qx = 0, qy = 0;
    io::readInt(q0); io::readInt(qx); io::readInt(qy);
    q0 = (q0 % MOD + MOD) % MOD;
    qx = (qx % MOD + MOD) % MOD;
    qy = (qy % MOD + MOD) % MOD;

    // r = qx, A = q0 + qy/(r-1), B = -qy/(r-1)
    ll invrm = modpow(((qx - 1) % MOD + MOD) % MOD, MOD - 2);   // 1/(r-1)  (题面保证 r>=2)
    ll A = ((ll)q0 + (ll)qy * invrm) % MOD;
    ll B = (MOD - (ll)qy * invrm % MOD) % MOD;
    int r = qx;

    // 阶乘 / 逆阶乘
    int maxf = n + 2;
    std::vector<int> fact((size_t)maxf), ifact((size_t)maxf);
    fact[0] = 1;
    for (int i = 1; i < maxf; ++i) fact[i] = (int)((u64)fact[i - 1] * (u64)i % (u64)MOD);
    ifact[maxf - 1] = (int)modpow(fact[maxf - 1], MOD - 2);
    for (int i = maxf - 1; i > 0; --i) ifact[i - 1] = (int)((u64)ifact[i] * (u64)i % (u64)MOD);

    // ---- 1) Taylor 平移: h(x) = f(x + B) ----
    // h_j = 1/j! * sum_{i>=j} (a_i * i!) * B^{i-j}/(i-j)!
    std::vector<int> u((size_t)n + 1), v((size_t)n + 1);
    for (int i = 0; i <= n; ++i) u[i] = (int)((u64)a[i] * (u64)fact[i] % (u64)MOD);
    {
        ll pw = 1;
        for (int k = 0; k <= n; ++k) {
            v[k] = (int)(pw * (u64)ifact[k] % (u64)MOD);
            pw = pw * B % MOD;
        }
    }
    std::vector<int> ru((size_t)n + 1);
    for (int i = 0; i <= n; ++i) ru[i] = u[n - i];
    std::vector<int> cv = convolve(ru, v);          // 长度 2n+1
    std::vector<int> h((size_t)n + 1);
    for (int j = 0; j <= n; ++j) h[j] = (int)((u64)cv[n - j] * (u64)ifact[j] % (u64)MOD);

    // ---- 2) 缩放: g_i = h_i * A^i ----
    std::vector<int> g((size_t)n + 1);
    {
        ll pw = 1;
        for (int i = 0; i <= n; ++i) {
            g[i] = (int)((u64)h[i] * (u64)pw % (u64)MOD);
            pw = pw * A % MOD;
        }
    }

    // ---- 3) chirp-z: 求 g(r^i), i = 1..Q ----
    // g(r^i) = r^{-C(i,2)} * sum_j [g_j r^{-C(j,2)}] * r^{C(i+j,2)}
    int maxk = n + Q + 2;
    std::vector<int> pw((size_t)maxk + 1), ipw((size_t)maxk + 1);
    {
        ll ir = modpow(r, MOD - 2);
        pw[0] = 1; ipw[0] = 1;
        ll cur = 1, curi = 1;             // r^{k-1} / r^{-(k-1)}
        for (int k = 1; k <= maxk; ++k) {
            pw[k] = (int)((u64)pw[k - 1] * (u64)cur % (u64)MOD);
            ipw[k] = (int)((u64)ipw[k - 1] * (u64)curi % (u64)MOD);
            cur = cur * r % MOD;
            curi = curi * ir % MOD;
        }
    }
    std::vector<int> Aj((size_t)n + 1), Bk((size_t)(n + Q + 2));
    for (int j = 0; j <= n; ++j) Aj[j] = (int)((u64)g[j] * (u64)ipw[j] % (u64)MOD);
    for (int k = 0; k <= n + Q; ++k) Bk[k] = pw[k];
    std::vector<int> Arj((size_t)n + 1);
    for (int j = 0; j <= n; ++j) Arj[j] = Aj[n - j];
    std::vector<int> cv2 = convolve(Arj, Bk);

    ll ans = 0;
    for (int i = 1; i <= Q; ++i) {
        ll s = cv2[(size_t)(i + n)];                 // sum_j A_j B_{i+j}
        ll val = (u64)s * (u64)ipw[i] % (u64)MOD;
        ans ^= val;
    }
    std::printf("%lld\n", ans);
    return 0;
}
