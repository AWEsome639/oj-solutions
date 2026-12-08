// UOJ #50 【UR #3】链式反应
//
// 计数模型：每个原子恰有一个"入射事件"：或被中子撞（父节点裂变产生的中子），
// 或被破坏死光照射。原子 1 由初始中子撞击。被中子撞的原子：要么变囧-2334(叶子)，
// 要么裂变(2 个中子子节点 + c 个光叶子，c ∈ A)；被光照的原子直接消失(叶子)。
// 所有边都指向编号更大的原子，结构是一棵以 1 为根、子节点无序的递增树：
// 内部点出度 = 2 + c (c ∈ A)，叶子出度 0。
//
// 设 T(x) = sum t_n x^n / n!（t_n = n 个原子的答案）。按"去掉最小标号根"得
//     T'(x) = 1 + A(x) * T(x)^2 / 2 ,  A(x) = sum_{c in A} x^c / c!
// 其中 1 对应"根是叶子"(仅 n=1)。已用两端点数验证：
//   A={0,2}: t = 1,0,1,0,10 ；A={0}: 1,0,1,0,4,0,34,0（与两样例逐项一致）。
//
// 这是一个一阶非线性 ODE，用牛顿迭代 O(n log n) 求解：
//   F(T) = T' - 1 - A T^2/2 , 线性化 F'(T)[h] = h' - (A T) h
//   解 h' - phi h = -E (phi = A*T) 用积分因子 G = exp(int phi)：
//   h = G * int( -E / G );  若 T 精确到 x^m，则 E = O(x^{m-1})，只需 G 到 x^m。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <algorithm>

using namespace std;

static const int MOD = 998244353;
static const int PRIMITIVE = 3;

static inline int addm(int a, int b) { int s = a + b; if (s >= MOD) s -= MOD; return s; }
static inline int subm(int a, int b) { int s = a - b; if (s < 0) s += MOD; return s; }
static inline int mulm(int a, int b) { return (int)((long long)a * b % MOD); }

static int pw(int a, long long e) {
    long long r = 1, b = a % MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

static void ntt(vector<int>& a, bool inv) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int w = pw(PRIMITIVE, (MOD - 1) / len);
        if (inv) w = pw(w, MOD - 2);
        int half = len >> 1;
        for (int i = 0; i < n; i += len) {
            long long cur = 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = (int)(cur * a[i + j + half] % MOD);
                a[i + j] = addm(u, v);
                a[i + j + half] = subm(u, v);
                cur = cur * w % MOD;
            }
        }
    }
    if (inv) {
        int ni = pw(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = mulm(a[i], ni);
    }
}

// truncated product, keep first `need` coefficients
static vector<int> multiply(const vector<int>& a, const vector<int>& b, int need) {
    if (need <= 0 || a.empty() || b.empty()) return vector<int>();
    int full = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < full) n <<= 1;
    vector<int> fa((size_t)n, 0), fb((size_t)n, 0);
    for (int i = 0; i < (int)a.size() && i < need; i++) fa[i] = a[i];
    for (int i = 0; i < (int)b.size() && i < need; i++) fb[i] = b[i];
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < n; i++) fa[i] = mulm(fa[i], fb[i]);
    ntt(fa, true);
    if ((int)fa.size() > need) fa.resize(need);
    return fa;
}

// inverse of a modulo x^n ; requires a[0] != 0
static vector<int> polyInv(const vector<int>& a, int n) {
    vector<int> b(1, pw(a[0], MOD - 2));
    int cur = 1;
    while (cur < n) {
        int m2 = cur * 2;
        if (m2 > n) m2 = n;
        vector<int> t;
        t.reserve((size_t)m2);
        for (int i = 0; i < m2 && i < (int)a.size(); i++) t.push_back(a[i]);
        vector<int> bt = multiply(b, t, m2);
        bt.resize((size_t)m2, 0);
        vector<int> c((size_t)m2, 0);
        c[0] = 2;
        for (int i = 0; i < m2; i++) c[i] = subm(c[i], bt[i]);
        b = multiply(b, c, m2);
        b.resize((size_t)m2, 0);
        cur = m2;
    }
    b.resize((size_t)n, 0);
    return b;
}

static vector<int> polyDer(const vector<int>& a) {
    vector<int> r;
    if (a.size() <= 1) return r;
    r.resize((size_t)a.size() - 1);
    for (int i = 1; i < (int)a.size(); i++) r[(size_t)(i - 1)] = mulm(a[i], i);
    return r;
}

// integral with zero constant term, keep n coefficients
static vector<int> polyInt(const vector<int>& a, int n, const vector<int>& inv) {
    vector<int> r((size_t)n, 0);
    for (int i = 0; i + 1 < n && i < (int)a.size(); i++) r[(size_t)(i + 1)] = mulm(a[i], inv[i + 1]);
    return r;
}

// log(a) modulo x^n, requires a[0] == 1
static vector<int> polyLog(const vector<int>& a, int n, const vector<int>& inv) {
    if (n <= 0) return vector<int>();
    if (n == 1) return vector<int>(1, 0);
    vector<int> d = polyDer(a);
    if ((int)d.size() > n - 1) d.resize((size_t)(n - 1));
    vector<int> ia = polyInv(a, n - 1);
    vector<int> q = multiply(d, ia, n - 1);
    return polyInt(q, n, inv);
}

// exp(a) modulo x^n, requires a[0] == 0
static vector<int> polyExp(const vector<int>& a, int n, const vector<int>& inv) {
    vector<int> g(1, 1);
    int m = 1;
    while (m < n) {
        int m2 = m * 2;
        if (m2 > n) m2 = n;
        vector<int> lg = polyLog(g, m2, inv);
        vector<int> h((size_t)m2, 0);
        for (int i = 0; i < m2; i++) {
            int av = (i < (int)a.size()) ? a[i] : 0;
            int lv = (i < (int)lg.size()) ? lg[i] : 0;
            h[(size_t)i] = subm(av, lv);
        }
        h[0] = addm(h[0], 1);
        g = multiply(g, h, m2);
        g.resize((size_t)m2, 0);
        m = m2;
    }
    g.resize((size_t)n, 0);
    return g;
}

int main() {
    int nmax = 0;
    if (scanf("%d", &nmax) != 1) return 0;
    static char buf[400005];
    if (scanf("%400004s", buf) != 1) return 0;
    int len = (int)strlen(buf);

    int N = nmax + 1;                        // T 需要 x^0..x^nmax 共 N 项
    vector<int> fact((size_t)N + 2, 1), invfact((size_t)N + 2, 1), inv((size_t)N + 3, 0);
    for (int i = 1; i <= N + 1; i++) fact[(size_t)i] = mulm(fact[(size_t)(i - 1)], i);
    invfact[(size_t)(N + 1)] = pw(fact[(size_t)(N + 1)], MOD - 2);
    for (int i = N + 1; i >= 1; i--) invfact[(size_t)(i - 1)] = mulm(invfact[(size_t)i], i);
    inv[1] = 1;
    for (int i = 2; i <= N + 2; i++) inv[(size_t)i] = mulm(MOD - MOD / i, inv[(size_t)(MOD % i)]);

    // A(x) = sum_{c in A} x^c / c!
    vector<int> Ac((size_t)N, 0);
    for (int i = 0; i < N && i < len; i++)
        if (buf[i] == '1') Ac[(size_t)i] = invfact[(size_t)i];

    const int half = inv[2];

    // Newton: T precise mod x^m, start with T = 0 (m = 1)
    vector<int> T(1, 0);
    int m = 1;
    while (m < N) {
        int target = m * 2;
        if (target > N) target = N;
        int k = target - m;

        // E = T' - 1 - A*T^2/2  (mod x^{target-1})
        int precE = target - 1;
        if (precE < 1) precE = 1;
        vector<int> Tsq = multiply(T, T, precE);
        vector<int> Atr;
        for (int i = 0; i < precE && i < (int)Ac.size(); i++) Atr.push_back(Ac[(size_t)i]);
        vector<int> AT2 = multiply(Atr, Tsq, precE);
        vector<int> E((size_t)precE, 0);
        for (int i = 0; i < precE; i++) {
            int v = 0;
            if (i + 1 < (int)T.size()) v = mulm(T[(size_t)(i + 1)], i + 1);
            if (i == 0) v = subm(v, 1);
            int t2 = (i < (int)AT2.size()) ? AT2[(size_t)i] : 0;
            v = subm(v, mulm(t2, half));
            E[(size_t)i] = v;
        }

        // phi = A*T (mod x^{m-1}),  Phi = int phi  (length m)
        int precPhi = m - 1;
        vector<int> Phi((size_t)m, 0);
        if (precPhi >= 1) {
            vector<int> Aphi;
            for (int i = 0; i < precPhi && i < (int)Ac.size(); i++) Aphi.push_back(Ac[(size_t)i]);
            vector<int> AT = multiply(Aphi, T, precPhi);
            for (int i = 0; i < precPhi && i < (int)AT.size(); i++)
                Phi[(size_t)(i + 1)] = mulm(AT[(size_t)i], inv[i + 1]);
        }

        // G = exp(Phi) mod x^m ; invG = 1/G mod x^k
        vector<int> G = polyExp(Phi, m, inv);
        vector<int> invG = polyInv(G, k);

        // E1[j] = -E[m-1+j] ; W = E1 * invG mod x^k
        vector<int> E1((size_t)k, 0);
        for (int j = 0; j < k; j++) {
            int idx = m - 1 + j;
            if (idx < precE) E1[(size_t)j] = subm(0, E[(size_t)idx]);
        }
        vector<int> W = multiply(E1, invG, k);
        W.resize((size_t)k, 0);

        // H = int( x^{m-1} W )  (length target)
        vector<int> H((size_t)target, 0);
        for (int j = 0; j < k; j++) {
            int deg = m + j;
            if (deg < target) H[(size_t)deg] = mulm(W[(size_t)j], inv[deg]);
        }

        // h = G * H (mod x^target), then T += h
        vector<int> h = multiply(G, H, target);
        h.resize((size_t)target, 0);
        for (int i = 0; i < m; i++) h[(size_t)i] = T[(size_t)i];
        T = h;
        m = target;
    }
    T.resize((size_t)N, 0);

    // output t_n = n! * [x^n] T
    for (int n = 1; n <= nmax; n++) {
        int ans = mulm(T[(size_t)n], fact[(size_t)n]);
        printf("%d\n", ans);
    }
    return 0;
}
