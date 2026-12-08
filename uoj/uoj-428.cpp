// UOJ #428 【集训队作业2018】普通的计数题
// 标准 IO（附件只有样例 .in/.out，无 .h / grader.cpp），必须带 main。
//
// 建模：每次操作恰好新增一个"原子"。第 1 类操作 = 生成叶子(标号 0)；
// 第 2 类操作 = 选若干存活原子为子节点、生成一个内部节点(标号 1)。
// 最终长度为 1  <=>  这 n 个原子构成一棵树（根 = 最后被创建的那个）。
// 约束只发生在内部节点的直接孩子上：x 个叶子孩子、y 个内部孩子，
//   y = 0 -> x ∈ B 且 x > 0（子序列非空）；y > 0 -> x ∈ A。
// 因为存活原子始终按创建次序排列，"选位置子序列" 的集合恰好由父子关系决定，
// 故方案数 = sum_T #(线性拓展) （根的标号 = n，父子偏序 <）。
//
// 令 A(z) 为带递增标号的树 EGF（x 记 size, 系数除 size!）。孩子是无序集合，
// 用"根必须拿最大标号"的求导技巧：整数树部分 W = A - z 满足
//      W' = Bs(z) + As(z) * (e^W - 1),
// 其中 As = sum_{x∈A} z^x/x!，Bs = sum_{x∈B, x>=1} z^x/x!，
// 答案 = n! * [z^n]A = n! * [z^n]W  (n>=2)。
//
// 解：令 u = 1 - e^{-W}，上式化为线性 ODE
//      u' = (As - Bs) * u + Bs,   u(0) = 0,
// 用 CDQ 分治 + NTT 逐项递推 u；再由 W' = u'/(1-u) 得
//      W[n] = (1/n) * [z^{n-1}] ( u' * inv(1-u) ).
// 总复杂度 O(n log^2 n)（CDQ）+ O(n log n)（多项式求逆）；无数据相关分支。

#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long ll;
static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

static inline int pw(int b, ll e) {
    ll r = 1, x = b;
    while (e) { if (e & 1) r = r * x % MOD; x = x * x % MOD; e >>= 1; }
    return (int)r;
}

static void ntt(std::vector<int>& a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) std::swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int w = pw(PRIMITIVE_ROOT, (MOD - 1) / len);
        if (inv) w = pw(w, MOD - 2);
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            ll wn = 1;
            for (int j = 0; j < half; j++) {
                int u0 = a[i + j];
                int v0 = (int)(wn * a[i + j + half] % MOD);
                int x = u0 + v0; if (x >= MOD) x -= MOD;
                int y = u0 - v0; if (y < 0) y += MOD;
                a[i + j] = x; a[i + j + half] = y;
                wn = wn * w % MOD;
            }
        }
    }
    if (inv) {
        int ninv = pw(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (int)((ll)a[i] * ninv % MOD);
    }
}

// a * b，只保留前 need 项
static std::vector<int> poly_mul(const std::vector<int>& a, const std::vector<int>& b, int need) {
    if (a.empty() || b.empty() || need <= 0) return std::vector<int>();
    int na = (int)a.size(), nb = (int)b.size();
    int tot = na + nb - 1;
    if (tot > need) tot = need;
    if (na <= 32 || nb <= 32) {
        std::vector<int> r(tot, 0);
        for (int i = 0; i < na; i++) {
            if (!a[i]) continue;
            int lim = nb;
            if (i + lim > tot) lim = tot - i;
            for (int j = 0; j < lim; j++) {
                r[i + j] = (int)((r[i + j] + (ll)a[i] * b[j]) % MOD);
            }
        }
        return r;
    }
    int n = 1;
    while (n < na + nb - 1) n <<= 1;
    std::vector<int> fa(n, 0), fb(n, 0);
    for (int i = 0; i < na; i++) fa[i] = a[i];
    for (int i = 0; i < nb; i++) fb[i] = b[i];
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < n; i++) fa[i] = (int)((ll)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize(tot);
    return fa;
}

// 多项式求逆，保留前 n 项；a[0] != 0
static std::vector<int> poly_inv(const std::vector<int>& a, int n) {
    std::vector<int> g(1, pw(a[0], MOD - 2));
    int m = 1;
    while (m < n) {
        int m2 = m << 1; if (m2 > n) m2 = n;
        int lim = m2; if (lim > (int)a.size()) lim = (int)a.size();
        std::vector<int> f(a.begin(), a.begin() + lim);
        std::vector<int> t = poly_mul(f, g, m2);
        t.resize(m2, 0);
        t[0] = (2 - t[0]) % MOD; if (t[0] < 0) t[0] += MOD;
        for (int i = 1; i < m2; i++) { if (t[i]) t[i] = MOD - t[i]; }
        g = poly_mul(g, t, m2);
        g.resize(m2, 0);
        m = m2;
    }
    return g;
}

// ---------- CDQ 求 u:  u' = c*u + b, u(0)=0,  (i+1)u[i+1] = sum_j c[j]u[i-j] + b[i] ----------
static std::vector<int> gC, gB, gU, gAcc, gInvNum;

static void cdq(int l, int r) {
    if (r - l == 1) {
        if (l == 0) {
            gU[0] = 0;
        } else {
            ll s = gAcc[l];
            if (l - 1 < (int)gB.size()) s += gB[l - 1];
            s %= MOD;
            gU[l] = (int)(s * gInvNum[l] % MOD);
        }
        return;
    }
    int mid = (l + r) >> 1;
    cdq(l, mid);
    int lenA = r - l;
    if (lenA > (int)gC.size()) lenA = (int)gC.size();
    std::vector<int> A(gC.begin(), gC.begin() + lenA);
    std::vector<int> B(gU.begin() + l, gU.begin() + mid);
    std::vector<int> C = poly_mul(A, B, r - l);
    // acc[i] += sum_{k in [l,mid)} c[i-1-k] * u[k]，故卷积下标为 i-1-l
    for (int i = mid; i < r; i++) {
        int idx = i - l - 1;
        if (idx < (int)C.size() && C[idx]) {
            int v = gAcc[i] + C[idx];
            if (v >= MOD) v -= MOD;
            gAcc[i] = v;
        }
    }
    cdq(mid, r);
}

static inline int readInt() {
    int c = getchar_unlocked();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) return 0;
        c = getchar_unlocked();
    }
    int sgn = 1;
    if (c == '-') { sgn = -1; c = getchar_unlocked(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar_unlocked(); }
    return x * sgn;
}

int main() {
    int n = readInt();
    int na = readInt();
    int nb = readInt();

    std::vector<char> inA(n + 1, 0), inB(n + 1, 0);
    for (int i = 0; i < na; i++) {
        int v = readInt();
        if (v >= 0 && v <= n) inA[v] = 1;
    }
    for (int i = 0; i < nb; i++) {
        int v = readInt();
        if (v >= 0 && v <= n) inB[v] = 1;
    }

    if (n == 1) { printf("1\n"); return 0; }

    // 阶乘 / 逆元 / 逆阶乘
    std::vector<int> fact(n + 1), invnum(n + 1), invfact(n + 1);
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = (int)((ll)fact[i - 1] * i % MOD);
    invfact[n] = pw(fact[n], MOD - 2);
    for (int i = n; i >= 1; i--) invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);
    invnum[1] = 1;
    for (int i = 2; i <= n; i++) invnum[i] = (int)((ll)(MOD - MOD / i) * invnum[MOD % i] % MOD);

    // As, Bs  (长度 n+1)
    std::vector<int> As(n + 1, 0), Bs(n + 1, 0);
    for (int x = 0; x <= n; x++) if (inA[x]) As[x] = invfact[x];
    for (int x = 1; x <= n; x++) if (inB[x]) Bs[x] = invfact[x];

    // c = As - Bs,  b = Bs
    std::vector<int> c(n + 1, 0);
    for (int x = 0; x <= n; x++) {
        int v = As[x] - Bs[x];
        if (v < 0) v += MOD;
        c[x] = v;
    }

    gC = c; gB = Bs;
    gU.assign(n + 1, 0);
    gAcc.assign(n + 1, 0);
    gInvNum = invnum;
    cdq(0, n + 1);

    // u[0..n] 已得。  m = 1 - u,  W' = u' * inv(m),  W[n] = (1/n) * [z^{n-1}](u'*inv(m))
    std::vector<int> m(n + 1, 0);
    m[0] = 1;
    for (int i = 1; i <= n; i++) m[i] = gU[i] ? (MOD - gU[i]) : 0;
    std::vector<int> invm = poly_inv(m, n + 1);

    std::vector<int> d(n, 0);  // u' 的前 n 项
    for (int i = 0; i < n; i++) d[i] = (int)((ll)(i + 1) * gU[i + 1] % MOD);

    std::vector<int> prod = poly_mul(d, invm, n);
    prod.resize(n, 0);
    ll Wn = (ll)prod[n - 1] * invnum[n] % MOD;

    ll ans = (ll)fact[n] * Wn % MOD;
    printf("%lld\n", ans);
    return 0;
}
