// LibreOJ #6569 仙人掌计数
//
// 【推导】
// 记 R(x) 为「有标号、且指定了一个根点」的仙人掌的指数型生成函数 (EGF)。
// 根点的每个块（2-连通分量）只能是：
//   (1) 桥：桥的另一端接出去一棵有根仙人掌 —— EGF 为 R；
//   (2) 长度 k>=3 的环：环上其余 k-1 个点各自挂一棵有根仙人掌；
//       以根点为起点绕环排这 k-1 个有序对象，顺/逆时针视为同一，
//       故排法 (k-1)!/2 种 —— EGF 为 R^{k-1}/2。
// 根点的块构成无标号集合（SET 构造给 exp），于是
//       R = x * exp( R + R^2/(2(1-R)) ).                          (*)
// 无根 → 有根：n 个标号点上每个无根结构恰对应 n 个「指定根点」的版本
// （标号结构的点数恒为 n，逐点挑选即可，无自同构问题），故
//       c_n = (1/n)[x^n]R,  答案 = n!*c_n = (n-1)!*[x^n]R.
//
// 【求解】
// 令 u = R/x（单位幂级数，u(0)=1），(* ) 等价于
//       F(u) = log u - A(x u) = 0,  A(t) = t + t^2/(2(1-t)).
// 注意 F'(u) = 1/u - x*A'(x u) 是**单位**幂级数（无极点），
// 故牛顿迭代
//       u <- u - F(u)/F'(u)
// 精度严格翻倍（每步 m -> 2m），全部用 NTT 多项式运算实现。
// 最后 [x^n]R = u[n-1]，答案 = (n-1)!*u[n-1] mod 998244353。
// 复杂度 O(N log N)，N = max n <= 131071。
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

static int modpow(long long a, long long e) {
    long long r = 1 % MOD;
    a %= MOD;
    if (a < 0) a += MOD;
    while (e > 0) {
        if (e & 1LL) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}

// ------------------------------- NTT -------------------------------
static int g_base = 1;
static vector<int> g_roots = {0, 1};

static void ensure_base(int nbase) {
    if (g_base >= nbase) return;
    g_roots.resize((size_t)1 << nbase);
    while (g_base < nbase) {
        int z = modpow(PRIMITIVE_ROOT, (MOD - 1) >> (g_base + 1));
        for (int i = 1 << (g_base - 1); i < (1 << g_base); i++) {
            g_roots[(size_t)2 * i] = g_roots[i];
            g_roots[(size_t)2 * i + 1] = (int)((long long)g_roots[i] * z % MOD);
        }
        g_base++;
    }
}

static void ntt(vector<int> &a, bool invert) {
    int n = (int)a.size();
    if (n <= 1) return;
    int nbase = __builtin_ctz((unsigned)n);
    ensure_base(nbase);
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 1; len < n; len <<= 1) {
        for (int i = 0; i < n; i += (len << 1)) {
            for (int j = 0; j < len; j++) {
                int u = a[i + j];
                int v = (int)((long long)a[i + j + len] * g_roots[(size_t)len + j] % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + len] = y;
            }
        }
    }
    if (invert) {
        reverse(a.begin() + 1, a.end());
        int inv_n = modpow(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (int)((long long)a[i] * inv_n % MOD);
    }
}

// 乘法，结果截断到 need 项
static vector<int> multiply(const vector<int> &a, const vector<int> &b, int need) {
    if (a.empty() || b.empty() || need <= 0) return vector<int>();
    int n = (int)a.size(), m = (int)b.size();
    long long full = (long long)n + m - 1;
    int outLen = (int)min<long long>(full, need);
    if ((long long)n * m <= 4096) {
        vector<int> c(outLen, 0);
        for (int i = 0; i < n; i++) {
            if (a[i] == 0) continue;
            int jmax = min(m, outLen - i);
            for (int j = 0; j < jmax; j++)
                c[i + j] = (int)((c[i + j] + (long long)a[i] * b[j]) % MOD);
        }
        return c;
    }
    int sz = 1;
    while ((long long)sz < full) sz <<= 1;
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(sz, 0);
    fb.resize(sz, 0);
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < sz; i++) fa[i] = (int)((long long)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize(outLen);
    return fa;
}

// --------------------------- 多项式基本运算 ---------------------------
static vector<int> inv_tab;  // 1..N 的模逆

static vector<int> poly_inv(const vector<int> &a, int n) {
    // 要求 a[0] != 0
    vector<int> b(1, modpow(a[0], MOD - 2));
    int m = 1;
    while (m < n) {
        int m2 = min(2 * m, n);
        vector<int> f(min((int)a.size(), m2));
        for (int i = 0; i < (int)f.size(); i++) f[i] = a[i];
        vector<int> fb = multiply(f, b, m2);
        fb.resize(m2, 0);
        for (int i = 0; i < m2; i++) fb[i] = fb[i] ? MOD - fb[i] : 0;  // 2 - f*b
        fb[0] = (fb[0] + 2) % MOD;
        b = multiply(b, fb, m2);
        b.resize(m2, 0);
        m = m2;
    }
    b.resize(n, 0);
    return b;
}

static vector<int> poly_deriv(const vector<int> &a) {
    int n = (int)a.size();
    if (n <= 1) return vector<int>();
    vector<int> r(n - 1);
    for (int i = 1; i < n; i++) r[i - 1] = (int)((long long)a[i] * i % MOD);
    return r;
}

// 积分：res[i] = a[i-1]/i，res[0] = 0，共 n 项
static vector<int> poly_integ(const vector<int> &a, int n) {
    vector<int> r(n, 0);
    int lim = min((int)a.size(), n - 1);
    for (int i = 0; i < lim; i++) r[i + 1] = (int)((long long)a[i] * inv_tab[i + 1] % MOD);
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q = 0;
    if (!(cin >> Q)) return 0;
    if (Q <= 0) return 0;
    vector<int> qs((size_t)Q, 0);
    int maxn = 0;
    for (int i = 0; i < Q; i++) {
        long long v = 0;
        cin >> v;                       // 题面保证 0 <= n < 131072
        qs[i] = (int)v;                 // 不做任何静默截断/夹取
        if ((int)v > maxn) maxn = (int)v;
    }

    const int INV2 = (MOD + 1) / 2;
    vector<int> fact;                   // fact[i] = i!
    vector<int> u;                      // u = R/x 的系数；[x^n]R = u[n-1]

    if (maxn >= 1) {
        fact.assign(maxn + 1, 1);
        for (int i = 1; i <= maxn; i++) fact[i] = (int)((long long)fact[i - 1] * i % MOD);

        int L = maxn;                   // 需要 u[0..maxn-1]
        inv_tab.assign(L + 2, 1);
        for (int i = 2; i <= L + 1; i++)
            inv_tab[i] = (int)((long long)(MOD - MOD / i) * inv_tab[MOD % i] % MOD);

        u.assign(1, 1);                 // u mod x^1 = 1
        int m = 1;
        while (m < L) {
            int M = min(2 * m, L);
            vector<int> B(u);
            B.resize(M, 0);

            // iu = 1/u （log 与 F' 共用一次求逆）
            vector<int> iu = poly_inv(B, M);

            // lg = log u = ∫ u'/u
            vector<int> lg;
            if (M <= 1) {
                lg.assign(M, 0);
            } else {
                vector<int> da = poly_deriv(B);
                vector<int> q = multiply(da, iu, M - 1);
                lg = poly_integ(q, M);
            }

            // w = x*u
            vector<int> w(M, 0);
            for (int i = 1; i < M; i++) w[i] = B[i - 1];

            // om = 1 - w （w[0] = 0）
            vector<int> om(M, 0);
            om[0] = 1;
            for (int i = 1; i < M; i++) om[i] = w[i] ? MOD - w[i] : 0;
            vector<int> iom = poly_inv(om, M);

            // A(xu) = w + w^2/(2(1-w))
            vector<int> w2 = multiply(w, w, M);
            vector<int> w2i = multiply(w2, iom, M);
            vector<int> A(M, 0);
            for (int i = 0; i < M; i++)
                A[i] = (int)((w[i] + (long long)w2i[i] * INV2) % MOD);

            // F = log u - A(xu)
            vector<int> Fv(M, 0);
            for (int i = 0; i < M; i++) {
                int t = lg[i] - A[i];
                if (t < 0) t += MOD;
                Fv[i] = t;
            }

            // F' = 1/u - x - x^2 * u * (2 - w) / (2 (1-w)^2)
            vector<int> tw(M, 0);
            tw[0] = 2;
            for (int i = 1; i < M; i++) tw[i] = w[i] ? MOD - w[i] : 0;
            vector<int> t1 = multiply(B, tw, M);
            vector<int> t2(M, 0);
            for (int i = 2; i < M; i++) t2[i] = t1[i - 2];
            vector<int> iom2 = multiply(iom, iom, M);
            vector<int> t3 = multiply(t2, iom2, M);
            vector<int> Fp(M, 0);
            for (int i = 0; i < M; i++) {
                int t = iu[i] - (int)((long long)t3[i] * INV2 % MOD);
                if (t < 0) t += MOD;
                Fp[i] = t;
            }
            if (M > 1) Fp[1] = (Fp[1] + MOD - 1) % MOD;   // - x

            vector<int> iFp = poly_inv(Fp, M);
            vector<int> delta = multiply(Fv, iFp, M);
            delta.resize(M, 0);

            u.assign(M, 0);
            for (int i = 0; i < M; i++) {
                int t = B[i] - delta[i];
                if (t < 0) t += MOD;
                u[i] = t;
            }
            m = M;
        }
    }

    string out;
    out.reserve((size_t)Q * 12);
    char buf[16];
    for (int i = 0; i < Q; i++) {
        int n = qs[i];
        int ans;
        if (n <= 0) {
            ans = 0;                    // EGF 常数项为 0：0 个点不计
        } else {
            // 答案 = (n-1)! * u[n-1]
            ans = (int)((long long)u[n - 1] * fact[n - 1] % MOD);
        }
        int len = snprintf(buf, sizeof(buf), "%d\n", ans);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
