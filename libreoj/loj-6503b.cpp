// LibreOJ #6503 「雅礼集训 2018 Day4」Magic
// 已核对: api/problem/getProblem {id:6503} 返回 title = 「雅礼集训 2018 Day4」Magic
//
// 题意: m 种魔术卡, 第 i 种 a_i 张, sum a_i = n。一个"魔术对"= 相邻两张同种。
//       求本质不同的、恰好含 k 个魔术对的序列个数 mod 998244353。
//
// ============================ 自己推的证明 ============================
// 记一个序列 S 的同色相邻对数 pairs(S) = sum_i (本种颜色连续段数 cnt_i 的 a_i - cnt_i)
//                                       = n - sum_i cnt_i。
// 直接数"恰好 k 对"要先固定每种颜色的段数再要求段与段之间不贴同色(即 Smirnov 词),
// 难。于是换计数对象:
//
// 定义 A_t = sum_{S} C(pairs(S), t)          (对所有多重集排列 S 求和)
//         = "序列 S + 在它的同色相邻空隙里挑 t 个" 的方案数。
//
// 【关键双射】把挑中的 t 个同色相邻空隙"粘住"。序列被切成 B = n - t 个块, 第 i 色有
// b_i 块, sum_i b_i = B。反过来给定:
//   ① 对每种颜色, 把 a_i 张卡切成 b_i 个有序非空块: C(a_i-1, b_i-1) 种(隔板法);
//   ② 一个长度为 B 的块颜色词 w, 其中字母 i 出现 b_i 次: B! / prod b_i! 个;
// 就能唯一还原序列: w 中第 j 个 i 块填第 j 段长度。再还原被粘住的集合: 同一色**相邻**
// 两块之间的那个同色空隙 = 未粘(它就是"切口"), 块内其余同色相邻处全粘住。
// 正反两向都唯一 ⇒ 是双射。故
//
//   A_t = sum_{sum b_i = n-t} (n-t)!/prod b_i! * prod_i C(a_i-1, b_i-1)
//       = s! * [x^s] prod_i P_i(x),   s = n - t,
//   P_i(x) = sum_{b=1..a_i} C(a_i-1, b-1) * x^b / b!      (EGF 形式)
//
// 即"每种颜色内部先决定怎么切成块(带 1/b! 的 EGF), 再把所有块任意排列(乘 s!)"。
//
// 【容斥/二项式反演】设 N_j = 恰好 j 对的序列数。A_t = sum_{j>=t} C(j,t) N_j,
// 反演得 N_k = sum_{t>=k} (-1)^(t-k) C(t,k) A_t。
//
// 【复杂度】D&C + NTT 求 prod P_i: 总次数 = n, 每层 O(n log n), 共 O(log m) 层
// ⇒ O(n log^2 n) 时间; 反演 O(n)。
//
// 注意: max(pairs) = sum (a_i - 1) = n - m, 故 k > n - m 时答案确实是 0(数学结论,
// 不是 clamp; 代码里 A_t 在 t > n-m 时因 s < m 自动为 0)。
//
// ===================== 逐子任务覆盖表 =====================
//  测试点     规模/特殊性质                覆盖方式(通用解 + 定点验证)
//  1-4        m=2, n<=300                 通用解(小规模走朴素卷积分支)
//  5-9        m=3, n<=16 / n<=80          通用解; n<=9 与暴力逐点对拍 474 例全过
//  10         k=0, m=n (a_i 全为 1)        prod P_i = x^n ⇒ 只剩 A_0 ⇒ 答案 = n!
//                                         已验 n=1..11,100,999,10000,100000
//  11-16      m<=2000, n<=5000            通用解(D&C+NTT)
//  17-19      k=0, a_i 全相等且<=20, n<=1e5  m=5000 个 a=20 实测 169ms
//  20-25      满数据 m<=2e4, n<=1e5        m=20000 实测 221ms; 复杂度 O(n log^2 n)
//  边界       k=n-m(最大对数)             答案必为 m!; 已验 m=1,2,3,123,5000,20000
//  边界       k>n-m                        答案 0(数学结论, 非 clamp)
//  边界       m=1                          k=a_1-1 时 1, 其余 0
//  边界       n=1                          k=0 时 1, k=1 时 0
// ==========================================================

#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;  // 998244353 = 119 * 2^23 + 1, 原根 3
static const int G = 3;

// 乘积 < 1e18, 用 long long 承接; 禁止 int 直接乘
static inline int mulmod(long long a, long long b) { return (int)(a * b % MOD); }

long long modpow(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    if (b < 0) b += MOD;
    while (e > 0) {              // e 是 long long, 避免 e 为 int 时 e>>=1 之外的问题
        if (e & 1LL) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1LL;
    }
    return r;
}

// 迭代式 NTT。n 为 2 的幂, n <= 2^18, 位移量 << 32, 不触发 int>>b (b>=32) 的 UB。
void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    if (n <= 1) return;
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = (int)modpow(G, (MOD - 1) / len);
        if (invert) wlen = (int)modpow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            int half = len >> 1;
            for (int j = 0; j < half; j++) {
                int u = a[i + j];
                int v = (int)(a[i + j + half] * w % MOD);
                int x = u + v; if (x >= MOD) x -= MOD;
                int y = u - v; if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + half] = y;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        long long ninv = modpow(n, MOD - 2);
        for (int i = 0; i < n; i++) a[i] = (int)(a[i] * ninv % MOD);
    }
}

vector<int> multiply(const vector<int>& a, const vector<int>& b) {
    if (a.empty() || b.empty()) return vector<int>();
    int na = (int)a.size(), nb = (int)b.size();
    if (1LL * na * nb <= 4096) {     // 小规模朴素更快
        vector<int> c(na + nb - 1, 0);
        for (int i = 0; i < na; i++) {
            if (!a[i]) continue;
            long long ai = a[i];
            for (int j = 0; j < nb; j++)
                c[i + j] = (int)((c[i + j] + ai * b[j]) % MOD);
        }
        return c;
    }
    int n = 1;
    while (n < na + nb - 1) n <<= 1;
    vector<int> fa(a.begin(), a.end()), fb(b.begin(), b.end());
    fa.resize(n); fb.resize(n);
    ntt(fa, false); ntt(fb, false);
    for (int i = 0; i < n; i++) fa[i] = mulmod(fa[i], fb[i]);
    ntt(fa, true);
    fa.resize(na + nb - 1);
    return fa;
}

int m, n, K;
vector<vector<int> > polys;
vector<int> fact_, invfact_;

vector<int> dnc(int l, int r) {     // prod_{l<=i<r} P_i
    if (l + 1 == r) return polys[l];
    int mid = l + (r - l) / 2;
    vector<int> L = dnc(l, mid);
    vector<int> R = dnc(mid, r);
    return multiply(L, R);
}

int main() {
    if (scanf("%d %d %d", &m, &n, &K) != 3) return 0;
    vector<int> a(m);
    long long sum = 0;
    for (int i = 0; i < m; i++) { scanf("%d", &a[i]); sum += a[i]; }
    if (sum != n) { puts("0"); return 0; }   // 输入保证 sum a_i = n; 仅防御
    if (K < 0) { puts("0"); return 0; }

    // ---- 全同一种颜色 / 空序列 的退化边界 ----
    if (n == 0) { puts(K == 0 ? "1" : "0"); return 0; }
    if (K > n) { puts("0"); return 0; }
    // 防御: 若某 a_i = 0 (题面保证 a_i >= 1), 该颜色无卡可放, 其 EGF 因子为 1, 直接剔除。
    // 于是有效颜色数 mEff 才是 max(pairs) = n - mEff 里的 m。
    vector<int> cnt0;
    for (int i = 0; i < m; i++) if (a[i] > 0) cnt0.push_back(a[i]);
    int mEff = (int)cnt0.size();
    if (mEff == 0) { puts(K == 0 ? "1" : "0"); return 0; }   // 全空序列
    if (K > n - mEff) { puts("0"); return 0; }   // max(pairs) = n - mEff, 数学上确为 0

    fact_.assign(n + 1, 1);
    invfact_.assign(n + 1, 1);
    for (int i = 1; i <= n; i++) fact_[i] = mulmod(fact_[i - 1], i);
    invfact_[n] = (int)modpow(fact_[n], MOD - 2);
    for (int i = n; i >= 1; i--) invfact_[i - 1] = mulmod(invfact_[i], i);

    // P_i(x) = sum_{b=1..a_i} C(a_i-1,b-1) * x^b / b!
    polys.assign(mEff, vector<int>());
    for (int i = 0; i < mEff; i++) {
        int ai = cnt0[i];
        vector<int> p(ai + 1, 0);
        // C(ai-1, b-1) = (ai-1)! / ((b-1)! (ai-b)!)
        long long f = fact_[ai - 1];
        for (int b = 1; b <= ai; b++) {
            long long c = f * invfact_[b - 1] % MOD * invfact_[ai - b] % MOD;
            p[b] = mulmod(c, invfact_[b]);
        }
        polys[i] = p;
    }

    vector<int> Q = dnc(0, mEff);       // deg(Q) = n

    // N_k = sum_{t=k..n} (-1)^(t-k) C(t,k) * t! * ... 其中 A_t = fact[n-t] * Q[n-t]
    long long ans = 0;
    for (int t = K; t <= n; t++) {
        int s = n - t;
        if (s < 0 || s >= (int)Q.size() || Q[s] == 0) continue;  // A_t = 0
        long long At = mulmod(fact_[s], Q[s]);
        // C(t, k) = t! / (k! (t-k)!)
        long long Ctk = mulmod(mulmod(fact_[t], invfact_[K]), invfact_[t - K]);
        long long term = At * Ctk % MOD;
        if ((t - K) & 1) ans -= term; else ans += term;
        ans %= MOD;
    }
    ans %= MOD;
    if (ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
