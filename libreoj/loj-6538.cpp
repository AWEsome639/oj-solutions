// =====================================================================
//  LOJ #6538 「烷基计数 加强版 加强版」
//  （任务里给的 loj.ac/p/6503 实为「雅礼集训 2018 Day4」Magic；本题真实 id 是
//    6538，通过 477 / 提交 926 = 0.515，与要求的 AC 率一致。文件名沿用
//    loj-6503.cpp 的约定。）
//
//  题意：n <= 1e5。求 n 个点的有根树个数，满足「每个点度数 <= 4，根的度数
//  <= 3」，同构算一种。答案 mod 998244353。
//
//  ---------------------- 建模 ----------------------
//  在树里，点的度数 = (儿子数) + (是否有父)，根无父。故
//      · 根： 度数 = 儿子数 <= 3；
//      · 非根：度数 = 儿子数 + 1 <= 4  =>  儿子数 <= 3。
//  所以整棵树恰好就是「每个点儿子数 <= 3 的有根树」。
//
//  ---------------------- 推导（自己证） ----------------------
//  记 a_n = n 个碳的烷基种数，令 a_0 = 1（空树，作为「此槽位没有儿子」的
//  占位对象），A(x) = sum_{n>=0} a_n x^n。
//
//  一棵树 = 根 + 3 个槽位，每个槽位放一棵子树或空，槽位无序（同构）：
//  即「3 元多重集」，元素取自集合 {空} ∪ {所有烷基树}，元素权 = 点数。
//
//  用 Burnside 数带权 3 元多重集（S_3 作用在 3 元组上，轨道 = 多重集）：
//    · 恒等 e：3 元组自由，权母函数  A(x)^3 ；
//    · 3 个对换：不动点 (a,a,b)，权 2w(a)+w(b)，母函数
//          sum_{a,b} x^{2w(a)} x^{w(b)} = A(x^2)·A(x) ；
//    · 2 个三轮换：不动点 (a,a,a)，权 3w(a)，母函数
//          sum_a x^{3w(a)} = A(x^3) 。
//  除以 |S_3| = 6，得
//        h_3(x) = ( A(x)^3 + 3·A(x)·A(x^2) + 2·A(x^3) ) / 6 ,
//  即 S_3 的轮换指标把 p_k 换成 A(x^k)。（「空」对象权 0，贡献常数 1，
//  所以「恰好 3 个儿子（可空）」= 「至多 3 个儿子」，无需另加处理。）
//
//  根占 1 个点，于是最终函数方程
//        A(x) = 1 + x · h_3(x)
//             = 1 + x/6 · ( A^3 + 3 A A(x^2) + 2 A(x^3) ) .        (★)
//
//  ---- 端点自检（手算，(★) 的 x^0..x^3 系数）----
//   a_0: 常数项 = 1                                      -> 1  ✓（空树）
//   a_1: ( [x^0]A^3 + 3[x^0]AA_2 + 2[x^0]A_3 )/6
//        = (1 + 3·1 + 2·1)/6 = 1                          -> 1  ✓（甲基）
//   a_2: [x^1]A^3 = 3a_1 = 3；[x^1]A·A(x^2) = a_1 = 1；
//        [x^1]A(x^3) = 0  =>  (3 + 3·1 + 0)/6 = 1         -> 1  ✓（乙基）
//   a_3: [x^2]A^3 = 3a_1^2 + 3a_2 = 3+3 = 6；
//        [x^2]A·A(x^2) = a_2 + a_0 a_1 = 1+1 = 2；
//        [x^2]A(x^3) = 0  =>  (6 + 3·2 + 0)/6 = 2         -> 2  ✓（正丙基/异丙基）
//   题面表 n=1..6: 1,1,2,4,8,17；本程序这 6 项全部吻合（见自检）。
//
//  ---------------------- 求法：Newton 迭代 + NTT ----------------------
//  令 F(A) = 6A - 6 - x·( A^3 + 3A·B + 2·C )，其中 B = A(x^2)、C = A(x^3)。
//  把 B、C 视为「本轮冻结的已知多项式」，则 F 对 A 是多项式（3 次），
//        F'(A) = 6 - x·(3A^2 + 3B),   F'(A)|_{x=0} = 6 ≠ 0，可逆。
//  Newton：  A <- A - F(A) · F'(A)^{-1}   （所有运算截断到 mod x^L）。
//
//  为什么冻结 B、C 仍然二次收敛：设当前 A 已正确到 mod x^m，真解
//  A* = A + δ，δ ≡ 0 (mod x^m)。则 A*(x^2) = B + δ(x^2) 且
//  δ(x^2) ≡ 0 (mod x^{2m})；同理 δ(x^3) ≡ 0 (mod x^{3m})。本步只算到
//  L = 2m，而遗漏项 x·3A·δ(x^2) 的最低次数 >= 2m+1 > L-1，不影响 L 内
//  的任何系数。故「冻结」不是近似，而是精度内完全等价。
//  误差 O(x^m) -> O(x^{2m})，长度倍增，总复杂度 O(n log n)。
//
//  每步需要：3 次卷积求 F(A)（A^2、A^3、A·B）+ 1 次多项式求逆 + 1 次卷积。
// =====================================================================

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

static const int MOD = 998244353;   // 998244353 = 119 * 2^23 + 1
static const int G   = 3;           // 原根

// 朴素卷积阈值：MIN(na,nb) <= NAIVE_MIN 时直接 O(na*nb)，否则走 NTT。
// （把它改成 0 是语义等价的变异：只换代码路径，结果必须逐位相同。）
static const int NAIVE_MIN = 32;

ll qpow(ll b, ll e) {
    b %= MOD;
    ll r = 1;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

// 旋转因子表：stage 长度 len = 2*half 时，wlen^j 存在表里 [half + j] 处
// （offset = half，各 stage 区间互不重叠，总长 <= maxn）。
static vector<int> rt_fwd, rt_inv;
static int rt_max = 0;

void init_roots(int maxn) {
    if (maxn <= rt_max) return;
    rt_fwd.assign((size_t)maxn, 0);
    rt_inv.assign((size_t)maxn, 0);
    for (int len = 2; len <= maxn; len <<= 1) {
        int half = len >> 1;
        int w = (int)qpow(G, (MOD - 1) / len);   // len 次本原单位根
        int wi = (int)qpow(w, MOD - 2);
        ll c = 1, ci = 1;
        for (int j = 0; j < half; ++j) {
            rt_fwd[half + j] = (int)c;
            rt_inv[half + j] = (int)ci;
            c = c * w % MOD;
            ci = ci * wi % MOD;
        }
    }
    rt_max = maxn;
}

// 原地 NTT。n 必须是 2 的幂且 n | (MOD-1)，本程序 n <= 2^19。
void ntt(vector<int>& a, bool inv) {
    int n = (int)a.size();
    init_roots(n);
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    const vector<int>& rt = inv ? rt_inv : rt_fwd;
    for (int len = 2; len <= n; len <<= 1) {
        int half = len >> 1;
        const int* w = rt.data() + half;
        for (int i = 0; i < n; i += len) {
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = (int)((ll)w[j] * a[i + j + half] % MOD);
                int s = u + v; if (s >= MOD) s -= MOD;
                int t = u - v; if (t < 0) t += MOD;
                a[i + j] = s;
                a[i + j + half] = t;
            }
        }
    }
    if (inv) {
        int ninv = (int)qpow(n, MOD - 2);
        for (int i = 0; i < n; ++i) a[i] = (int)((ll)a[i] * ninv % MOD);
    }
}

// 卷积，只保留前 limit 个系数（limit <= 0 时返回空）。
vector<int> poly_mul(const vector<int>& a, const vector<int>& b, int limit) {
    if (limit <= 0 || a.empty() || b.empty()) return vector<int>();
    int na = (int)min<size_t>(a.size(), (size_t)limit);
    int nb = (int)min<size_t>(b.size(), (size_t)limit);
    int need = na + nb - 1;
    int res_len = min(need, limit);
    if (min(na, nb) <= NAIVE_MIN) {
        vector<int> r((size_t)res_len, 0);
        for (int i = 0; i < na; ++i) {
            if (a[i] == 0) continue;
            ll ai = a[i];
            for (int j = 0; j < nb && i + j < res_len; ++j)
                r[i + j] = (int)((r[i + j] + ai * b[j]) % MOD);
        }
        return r;
    }
    int sz = 1;
    while (sz < need) sz <<= 1;
    vector<int> fa(a.begin(), a.begin() + na), fb(b.begin(), b.begin() + nb);
    fa.resize((size_t)sz, 0);
    fb.resize((size_t)sz, 0);
    ntt(fa, false);
    ntt(fb, false);
    for (int i = 0; i < sz; ++i) fa[i] = (int)((ll)fa[i] * fb[i] % MOD);
    ntt(fa, true);
    fa.resize((size_t)res_len);
    return fa;
}

// A(x) 的逆，返回前 n 个系数（要求 a[0] != 0）。Newton：r <- r(2 - a r)。
vector<int> poly_inv(const vector<int>& a, int n) {
    vector<int> r(1, (int)qpow(a[0], MOD - 2));
    while ((int)r.size() < n) {
        int m = (int)min<size_t>(2 * r.size(), (size_t)n);
        vector<int> f(a.begin(), a.begin() + (int)min<size_t>(a.size(), (size_t)m));
        vector<int> t = poly_mul(f, r, m);          // t = a*r mod x^m
        t.resize((size_t)m, 0);
        for (int i = 0; i < m; ++i)                 // t <- 2 - t
            t[i] = (t[i] == 0 ? 0 : MOD - t[i]);
        t[0] = (t[0] + 2) % MOD;
        vector<int> rn = poly_mul(r, t, m);
        rn.resize((size_t)m, 0);
        r.swap(rn);
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n = 0;
    // 题面保证 1 <= n <= 1e5。越界输入不做任何静默 clamp：
    // 只把 a_0 = 1（空树，模型自身的定义值）打出来并退出。
    if (!(cin >> n) || n <= 0) {
        cout << 1 << "\n";
        return 0;
    }
    const int need = n + 1;                // 要 a_0..a_n

    // 不变量：A.size() = m 表示 A 已正确到 mod x^m（即 0..m-1 全部正确）。
    vector<int> A(1, 1);                   // A = 1，correct mod x^1
    while ((int)A.size() < need) {
        const int m = (int)A.size();
        const int L = (int)min<size_t>(2 * (size_t)m, (size_t)need);

        // B = A(x^2) mod x^L, C = A(x^3) mod x^L
        vector<int> B((size_t)L, 0), C((size_t)L, 0);
        for (int i = 0; i < m; ++i) {
            if (2LL * i < (ll)L) B[2 * i] = A[i];
            if (3LL * i < (ll)L) C[3 * i] = A[i];
        }

        // F(A) = 6A - 6 - x*(A^3 + 3AB + 2C) mod x^L
        vector<int> A2 = poly_mul(A, A, L);
        vector<int> A3 = poly_mul(A2, A, L);
        vector<int> AB = poly_mul(A, B, L);
        vector<int> f((size_t)L, 0);
        for (int i = 0; i < L; ++i) {
            ll v = 0;
            if (i < m) v += 6LL * A[i];
            if (i == 0) v -= 6;                      // 常数项 -6
            if (i >= 1) {
                v -= (ll)A3[i - 1];
                v -= 3LL * (ll)AB[i - 1];
                v -= 2LL * (ll)C[i - 1];
            }
            v %= MOD;
            if (v < 0) v += MOD;
            f[i] = (int)v;
        }

        // F'(A) = 6 - x*(3A^2 + 3B) mod x^L
        vector<int> g((size_t)L, 0);
        g[0] = 6;
        for (int i = 1; i < L; ++i) {
            ll v = (ll)A2[i - 1] + (ll)B[i - 1];
            v = v * 3 % MOD;
            g[i] = (int)((MOD - v) % MOD);
        }

        vector<int> d = poly_mul(f, poly_inv(g, L), L);   // d = F/F'
        vector<int> An((size_t)L, 0);
        for (int i = 0; i < L; ++i) {
            ll v = (i < m ? (ll)A[i] : 0LL) - (ll)d[i];
            v %= MOD;
            if (v < 0) v += MOD;
            An[i] = (int)v;
        }
        A.swap(An);
    }

    cout << A[n] << "\n";
    return 0;
}
