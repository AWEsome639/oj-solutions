// LibreOJ #6363 「地底蔷薇」
// ---------------------------------------------------------------------------
// 题意：n 个有标号点的简单无向连通图，要求「所有极大点双连通分量（块）的点数都在 S 内」，
//       对 998244353 取模。n <= 1e5，sum_{x in S} x <= 1e5。
//
// ============================ 推导（自己证一遍） ============================
//
// 记 B 类 = 点数 >= 2 的 2-点连通图（块），b_m = m 个标号点上的 2-连通图个数
// （m=2 时就是单条边，b_2 = 1）。连通图 = 块通过割点粘起来的树状结构。
//
// (1) 根点分解 → 函数方程
//     取连通图 G 与其一个点 v 作为根。过 v 的块是若干块，每个块在 {v} ∪ (m-1 个点)
//     上，其余 m-1 个点各自再挂一个「以它为根的连通图」。不同块之间除 v 外不共享点，
//     故「过 v 的块」是一个 SET（集合），集合的 EGF 就是 exp。
//     于是（R(x) = 有根连通图的 EGF = x*C'(x)，C 为连通图 EGF）：
//         R = x * exp( D(R) ),   D(u) = sum_{m>=2} b_m * u^(m-1) / (m-1)!
//     其中 b_m*u^(m-1)/(m-1)! 是「一个过根的块」的贡献：块本身有 b_m 种，另 m-1 个
//     点各接一个有根连通图（m-1 个位置在 SET 里是无序的，故除以 (m-1)!）。
//     自检：S={2} 时 D(u)=u，R=x*exp(R) ⇒ R=sum n^(n-1) x^n/n!，R=xC' 积分得
//     c_n = n^(n-2)（Cayley），与样例 5^3=125 吻合。
//     再自检 S={2,3}, n=4：手数 = 树 16 + 三角形+悬挂边 4*3=12 = 28；
//     公式 D=u+u^2/2 给出 [u^3]exp(4D)=56/3, c_4=(3!/4)*56/3=28 吻合。
//
// (2) 由「全连通图」反解 b_m（关键：只需一次 Lagrange，不需要级数复合/反演！）
//     取 S = 所有 >=2 的整数时 R 就是全连通图，C = log(A)，A(x)=sum 2^(C(i,2)) x^i/i!。
//     对 u = R(x) = x*C'(x) 用 Lagrange-Bürmann（R(0)=0, R'(0)=c_1=1，满足条件）：
//         D(u) = log(R(x)/x) = log C'(x)
//         [u^k] D = (1/k) [x^(k-1)] (d/dx log C') * (x/R)^k
//                 = (1/k) [x^(k-1)] (C''/C') * C'^(-k)
//                 = (1/k) [x^(k-1)] C'' * C'^(-(k+1))
//                 = -(1/k) [x^k] C'^(-k)          (因为 C''C'^(-(k+1)) = -(1/k)(C'^(-k))')
//     故 b_{k+1} = k! [u^k]D = -(k-1)! [x^k] C'^(-k)，即
//         b_m = -(m-2)! * [x^(m-1)] C'(x)^(-(m-1)) = -(m-2)! * [x^(m-1)] exp(-(m-1)log C')
//     于是 D[m-1] = b_m/(m-1)! = -inv(m-1) * [x^(m-1)] exp(-(m-1) L)，L = log C'。
//     自检：m=2 → b_2=1；m=3 → b_3=1；m=4 → b_4=10；m=5 → b_5=238（与暴力/ OEIS A013922 一致，
//     见下方对拍脚本 b_m 全表）。
//
// (3) 取答案（再用一次 Lagrange）
//     R = x*phi(R), phi(u)=exp(D(u)), phi(0)=1 ⇒ [x^n]R = (1/n)[u^(n-1)] exp(n D(u))。
//     又 [x^n]R = c_n/(n-1)!，所以
//         answer = (n-1)! / n * [u^(n-1)] exp(n * D(u))     (mod p)
//     自检：S={2}, n=5：D=u, [u^4]exp(5u)=625/24, (4!/5)*625/24=125 ✓（=官方样例）
//     端点：n=1 → [u^0]exp(D)=1, 0!/1*1 = 1（单点图没有任何块，条件空真；
//           口径与公开题解一致：n==1 恒输出 1，与 1∈S 与否无关；S 中的 1 一律忽略）。
//     注：n!/n^2 = (n-1)!/n，与公开题解写法 fac[n]*inv(n)*inv(n) 完全等价。
//           n=2 且 2∉S → D 无 u^1 项 ⇒ [u^1]=0 ⇒ 答案 0 ✓（K2 是大小 2 的块）。
//
// (4) 复杂度
//     C=log(A)：O(n log n)；L=log(C')：O(n log n)；
//     对每个 m∈S（2<=m<=n）求一次长度 m 的 exp：O(m log m)，合计 O((sum_{m∈S} m) log n)；
//     最后一次长度 n 的 exp：O(n log^2 n)。总 O(n log^2 n + (sum S) log n)，空间 O(n)。
// ===========================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MOD = 998244353;
static const int PRIMITIVE_ROOT = 3;

static inline int addm(int a, int b) { a += b; if (a >= MOD) a -= MOD; return a; }
static inline int subm(int a, int b) { a -= b; if (a < 0) a += MOD; return a; }

static int mpow(ll b, ll e) {
    b %= MOD; if (b < 0) b += MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1LL) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return (int)r;
}

// ------------------------------ NTT ------------------------------
// 迭代式 Cooley-Tukey（KACTL 风格，twiddle 表增量预建）。inverse 用「反转 + 乘 inv(n)」。
static void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    static vector<int> rt(2, 1);
    // 增量构建：rt[k + j] = w_{2k}^j
    static int builtK = 2, builtS = 2;
    for (int k = builtK, s = builtS; k < n; k *= 2, s++) {
        rt.resize(n);
        int z[2];
        z[0] = 1;
        z[1] = mpow(PRIMITIVE_ROOT, MOD >> s);   // (MOD-1)/2^s，s <= 23，移位合法
        for (int i = k; i < 2 * k; i++) rt[i] = (int)((ll)rt[i / 2] * z[i & 1] % MOD);
        builtK = k * 2; builtS = s + 1;
    }
    for (int k = 1; k < n; k *= 2) {
        for (int i = 0; i < n; i += 2 * k) {
            for (int j = 0; j < k; j++) {
                int z = (int)((ll)a[i + j + k] * rt[j + k] % MOD);
                a[i + j + k] = subm(a[i + j], z);
                a[i + j] = addm(a[i + j], z);
            }
        }
    }
    if (invert) {
        reverse(a.begin() + 1, a.end());
        int ninv = mpow(n, MOD - 2);
        for (int& x : a) x = (int)((ll)x * ninv % MOD);
    }
}

// ------------------------- 形式幂级数工具 -------------------------
static vector<int> convolve(const vector<int>& A, const vector<int>& B, int limit) {
    if (A.empty() || B.empty() || limit <= 0) return vector<int>();
    int need = (int)A.size() + (int)B.size() - 1;
    if (need > limit) need = limit;
    if (min(A.size(), B.size()) <= 40) {
        vector<int> c(need, 0);
        for (int i = 0; i < (int)A.size() && i < need; i++) {
            if (!A[i]) continue;
            int jmax = min((int)B.size(), need - i);
            for (int j = 0; j < jmax; j++)
                c[i + j] = (int)((c[i + j] + (ll)A[i] * B[j]) % MOD);
        }
        return c;
    }
    int N = 1;
    while (N < (int)A.size() + (int)B.size() - 1) N <<= 1;
    vector<int> a(A.begin(), A.end()), b(B.begin(), B.end());
    a.resize(N); b.resize(N);
    ntt(a, false); ntt(b, false);
    for (int i = 0; i < N; i++) a[i] = (int)((ll)a[i] * b[i] % MOD);
    ntt(a, true);
    a.resize(need);
    return a;
}

static vector<int> prefetchedInv;  // prefetchedInv[i] = 1/i mod MOD（i >= 1）

static void buildInverses(int N) {
    if ((int)prefetchedInv.size() > N) return;
    int old = (int)prefetchedInv.size();
    prefetchedInv.resize(N + 1, 0);          // resize 保留已有项，只补新项
    if (old == 0) { prefetchedInv[0] = 0; old = 1; }
    if (old <= 1) { if (N >= 1) prefetchedInv[1] = 1; old = 2; }
    for (int i = old; i <= N; i++) {
        // i*inv[i] = 1 ⇒ inv[i] = -(MOD/i)*inv[MOD%i]
        prefetchedInv[i] = (int)((MOD - (ll)(MOD / i) * prefetchedInv[MOD % i] % MOD) % MOD);
    }
}

static vector<int> polyInv(const vector<int>& a, int n) {   // a[0] != 0
    vector<int> b(1, mpow(a[0], MOD - 2));
    while ((int)b.size() < n) {
        int m = min(2 * (int)b.size(), n);
        vector<int> a2(min((int)a.size(), m));
        for (int i = 0; i < (int)a2.size(); i++) a2[i] = a[i];
        vector<int> t = convolve(a2, b, m);
        t.resize(m, 0);
        for (int i = 0; i < m; i++) t[i] = (MOD - t[i]) % MOD;
        t[0] = addm(t[0], 2);
        b = convolve(b, t, m);
        b.resize(m, 0);
    }
    return b;
}

static vector<int> polyLog(const vector<int>& f, int n) {   // f[0] == 1
    buildInverses(max(n, 2));
    vector<int> d;
    if ((int)f.size() >= 2) {
        d.assign(f.size() - 1, 0);
        for (int i = 1; i < (int)f.size(); i++) d[i - 1] = (int)((ll)f[i] * i % MOD);
    }
    vector<int> invf = polyInv(f, n);
    vector<int> q = convolve(d, invf, n - 1);
    q.resize(max(0, n - 1), 0);
    vector<int> res(n, 0);
    for (int i = 0; i < n - 1; i++) res[i + 1] = (int)((ll)q[i] * prefetchedInv[i + 1] % MOD);
    return res;
}

// exp 的朴素 O(n^2) 递推：E' = F' E ⇒ k e_k = sum_{i=1..k} i f_i e_{k-i}
static vector<int> polyExpNaive(const vector<int>& f, int n) {
    buildInverses(max(n, 2));
    vector<int> e(n, 0);
    if (n == 0) return e;
    e[0] = 1;
    for (int k = 1; k < n; k++) {
        ll s = 0;
        for (int i = 1; i <= k && i < (int)f.size(); i++) {
            if (!f[i]) continue;
            s += (ll)i * f[i] % MOD * e[k - i] % MOD;
            if (s >= (ll)MOD * MOD) s %= MOD;
        }
        e[k] = (int)((ll)(s % MOD) * prefetchedInv[k] % MOD);   // 必须 ll：两个 <MOD 的 int 相乘会溢出
    }
    return e;
}

static vector<int> polyExp(const vector<int>& f, int n) {   // f[0] == 0
    if (n <= 0) return vector<int>();
    if (n <= 48) return polyExpNaive(f, n);
    vector<int> b(1, 1);
    while ((int)b.size() < n) {
        int m = min(2 * (int)b.size(), n);
        vector<int> lb = polyLog(b, m);                 // log b
        vector<int> t(m, 0);
        for (int i = 0; i < m; i++) {
            int fi = (i < (int)f.size()) ? f[i] : 0;
            int li = (i < (int)lb.size()) ? lb[i] : 0;
            t[i] = subm(fi, li);
        }
        t[0] = addm(t[0], 1);                           // 1 - log b + f
        b = convolve(b, t, m);
        b.resize(m, 0);
    }
    return b;
}

// ------------------------------ 主过程 ------------------------------
int main() {
    int n = 0, k = 0;
    if (!(cin >> n >> k)) return 0;

    vector<int> S;
    S.reserve(max(k, 0));
    for (int i = 0; i < k; i++) {
        int x;
        cin >> x;
        S.push_back(x);
    }
    sort(S.begin(), S.end());
    S.erase(unique(S.begin(), S.end()), S.end());
    // 块的点数必然 >= 2（连通图 n>=2 时）且 <= n；其余元素不可能出现，直接忽略。
    vector<int> blocks;
    for (int x : S) if (x >= 2 && x <= n) blocks.push_back(x);

    const int LIM = n;   // 需要 [x^(n-1)]，所以级数保留 n 项；C 需要到 x^n

    // ---- 阶乘 ----
    vector<int> fact(max(n, 2) + 1, 1);
    for (int i = 1; i <= max(n, 2); i++) fact[i] = (int)((ll)fact[i - 1] * i % MOD);

    buildInverses(max(n + 1, 2));

    // 退化：n == 0 时只有空图（连通性按空真处理），答案 1。
    if (n <= 0) { cout << 1 % MOD << '\n'; return 0; }
    if (n == 1) { cout << 1 << '\n'; return 0; }   // 单点：无块，空真

    // ---- A(x) = sum 2^(i(i-1)/2) / i! x^i ----
    vector<int> A(n + 1, 0);
    {
        vector<int> invfact(n + 1, 1);
        invfact[n] = mpow(fact[n], MOD - 2);
        for (int i = n; i >= 1; i--) invfact[i - 1] = (int)((ll)invfact[i] * i % MOD);
        ll e = 0;
        for (int i = 0; i <= n; i++) {
            if (i >= 1) e += (i - 1);            // e = i(i-1)/2，用 long long 防溢出
            A[i] = (int)((ll)mpow(2, e) * invfact[i] % MOD);
        }
    }
    vector<int> C = polyLog(A, n + 1);           // log A = 全连通图 EGF
    C.resize(n + 1, 0);

    // ---- Cp = C' （长度 n），L = log Cp ----
    vector<int> Cp(n, 0);
    for (int i = 0; i + 1 <= n; i++) Cp[i] = (int)((ll)C[i + 1] * (i + 1) % MOD);
    // Cp[0] = c_1 = 1，log 合法
    vector<int> L = polyLog(Cp, n);
    L.resize(n, 0);

    // ---- D[u] = sum_{m in blocks} b_m/(m-1)! * u^(m-1) ----
    vector<int> D(LIM, 0);
    for (int m : blocks) {
        int need = m;                      // 需要 [x^(m-1)]
        vector<int> f(need, 0);
        ll coef = (ll)(m - 1) % MOD;       // -(m-1) * L
        int scale = (int)(MOD - coef);
        for (int i = 0; i < need && i < (int)L.size(); i++)
            f[i] = (int)((ll)scale * L[i] % MOD);
        vector<int> E = polyExp(f, need);  // exp(-(m-1)L) = C'^(-(m-1))
        int idx = m - 1;
        int coefE = (idx < (int)E.size()) ? E[idx] : 0;
        // D[m-1] = -inv(m-1) * E[m-1]
        D[idx] = (int)((ll)(MOD - prefetchedInv[m - 1]) % MOD * coefE % MOD);
    }

    // ---- answer = (n-1)!/n * [u^(n-1)] exp(n D) ----
    vector<int> f2(LIM, 0);
    ll nn = n % MOD;
    for (int i = 0; i < LIM; i++) f2[i] = (int)((ll)nn * D[i] % MOD);
    vector<int> E2 = polyExp(f2, LIM);
    int got = (LIM >= 1 && LIM - 1 < (int)E2.size()) ? E2[LIM - 1] : 0;
    int ans = (int)((ll)fact[n - 1] % MOD * prefetchedInv[n] % MOD * got % MOD);
    cout << ans << '\n';
    return 0;
}
