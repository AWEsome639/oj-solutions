// UOJ #54 【WC2014】时空穿梭
//
// 记 c 个点为 P_1..P_c（每维严格递增）。P_k - P_1 同向整数向量，
// 设 P_k = P_1 + t_k * u，u 为本原整数向量（gcd=1、各分量 >0），t_k 为整数，0=t_1<...<t_c。
// 取 k = t_c：P_1 每维有 (m_j - k u_j) 种取法；t_2..t_{c-1} 从 1..k-1 中选 C(k-1,c-2) 种。
//
//   ans = sum_{k} C(k-1,c-2) * sum_{u 本原} prod_j (m_j - k u_j)
//
// Möbius 处理本原条件（sum_{u 本原} f(u) = sum_d mu(d) sum_v f(dv)），令 q = k d：
//
//   ans = sum_{q>=1} W_c(q) * prod_j F(m_j, q)
//   W_c(q) = sum_{d|q} mu(d) * C(q/d - 1, c-2)
//   F(m,q) = L*m - q*L*(L+1)/2,  L = floor((m-1)/q)
//
// q 上界 = min_j m_j - 1。做题两条路：
//   ①  直接枚举 q            O(qmax * n)
//   ②  按 L_j 的分段（块内 F_j = a_j + b_j q） + W(q)q^k 前缀和   O(blocks * n^2)
// 每条数据按估算代价二选一，两路都做过对拍。n = 1 时任意 c 点必共线，直接 C(m,c)。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <climits>
#include <cfloat>
#include <algorithm>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <functional>
#include <numeric>
#include <iostream>
#include <iterator>
#include <array>

using namespace std;

static const int MOD = 10007;
static const int MAXM = 100000;
static const int MAXN = 11;
static const int MAXC = 20;

static int muTab[MAXM + 1];

// C(x, k) mod MOD，0 <= k < MOD。
// Lucas：k < MOD ⇒ k 的高位全 0 ⇒ C(x,k) ≡ C(x mod MOD, k) mod MOD（k > x mod MOD 时为 0）。
// 所以只要 p 以内的阶乘表即可 O(1)，x 可到 1e5（本项目 k <= 18 < MOD，MOD 为素数）。
static int factP[MOD], invFactP[MOD];

static inline int binomSmall(long long x, int k) {
    if (k < 0) return 0;
    if (x < (long long)k) return 0;
    int r = (int)(x % MOD);
    if (k > r) return 0;
    return (int)((long long)factP[r] * invFactP[k] % MOD * invFactP[r - k] % MOD);
}

static inline long long powmod(long long b, long long e) {
    long long r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

static void initGlobal() {
    factP[0] = 1;
    for (int i = 1; i < MOD; i++) factP[i] = (int)((long long)factP[i - 1] * i % MOD);
    invFactP[MOD - 1] = (int)powmod(factP[MOD - 1], MOD - 2);
    for (int i = MOD - 1; i >= 1; i--) invFactP[i - 1] = (int)((long long)invFactP[i] * i % MOD);

    static int primes[10000];
    static char isComp[MAXM + 1];
    int cnt = 0;
    muTab[1] = 1;
    for (int i = 2; i <= MAXM; i++) {
        if (!isComp[i]) {
            primes[cnt++] = i;
            muTab[i] = -1;
        }
        for (int j = 0; j < cnt; j++) {
            long long v = (long long)i * primes[j];
            if (v > MAXM) break;
            isComp[v] = 1;
            if (i % primes[j] == 0) {
                muTab[v] = 0;
                break;
            } else {
                muTab[v] = -muTab[i];
            }
        }
    }
}

// W_c(q)，q = 1..limit
static vector<int> buildW(int c, int limit) {
    vector<int> W(limit + 1, 0);
    if (c < 2) return W;
    int k = c - 2;
    for (int d = 1; d <= limit; d++) {
        int md = muTab[d];
        if (md == 0) continue;
        for (int q = d, t = 1; q <= limit; q += d, t++) {
            int b = binomSmall((long long)t - 1, k);
            if (b == 0) continue;
            int &w = W[q];
            if (md > 0) {
                w += b;
                if (w >= MOD) w -= MOD;
            } else {
                w -= b;
                if (w < 0) w += MOD;
            }
        }
    }
    return W;
}

struct Query {
    int n, c;
    vector<int> m;   // 升序
};

// ---------- 路径 ①：直接枚举 q ----------
static int solveDirect(const Query &q, const vector<int> &W) {
    int qmax = q.m[0] - 1;                  // m 已升序
    if (qmax > MAXM - 1) qmax = MAXM - 1;
    if (qmax < q.c - 1) return 0;

    const int n = q.n;
    const int *m = &q.m[0];
    int F[MAXN], B[MAXN], hi[MAXN];
    for (int j = 0; j < n; j++) {
        F[j] = 0;
        B[j] = 0;
        hi[j] = 0;          // hi < q 触发第一轮按当前 q 精确重算
    }
    long long acc = 0;
    for (int qq = 1; qq <= qmax; qq++) {
        long long prod = 1;
        for (int j = 0; j < n; j++) {
            if (qq > hi[j]) {
                int L = (m[j] - 1) / qq;
                if (L == 0) { prod = 0; break; }
                hi[j] = (m[j] - 1) / L;
                long long tri = (long long)L * (L + 1) / 2 % MOD;
                B[j] = (int)((MOD - tri) % MOD);          // F(q+1) = F(q) + B
                long long triq = tri * qq % MOD;          // F(q) = L*m - q*tri
                F[j] = (int)(((long long)L * m[j] % MOD - triq + MOD) % MOD);
            } else {
                F[j] += B[j];
                if (F[j] >= MOD) F[j] -= MOD;
            }
            if (j & 1) {
                prod = prod * F[j] % MOD;     // 两维合并一次取模
            } else {
                prod = prod * F[j];
            }
            // 注意：不能在这里 break —— F[j] 是跨 q 增量维护的，跳过会留下陈旧值
        }
        if (n & 1) prod %= MOD;
        if (prod) acc += (long long)W[qq] * prod;
    }
    return (int)(acc % MOD);
}

// ---------- 路径 ②：按 L_j 分块 + 前缀幂和 ----------
// S[k][x] = sum_{q=1..x} W_c(q) * q^k  (mod MOD), k = 0..n
struct PrefixSet {
    int n;            // 最高阶
    int stride;       // = n+1
    int limit;        // 最大 q
    vector<int> S;    // S[q*stride + k] = sum_{1<=t<=q} W_c(t) * t^k  (mod MOD)
    void build(const vector<int> &W, int n_) {
        n = n_;
        stride = n + 1;
        limit = (int)W.size() - 1;
        S.assign((size_t)(limit + 1) * (size_t)stride, 0);
        long long run[MAXN + 1];
        for (int k = 0; k <= n; k++) run[k] = 0;
        const bool heavy = (n >= 6);
        for (int q = 1; q <= limit; q++) {
            int w = W[q];
            int *dst = &S[(size_t)q * stride];
            if (w) {
                long long pw = 1;
                for (int k = 0; k <= n; k++) {
                    run[k] += (long long)w * pw;
                    if (run[k] > (long long)MOD * MOD * 8) run[k] %= MOD;
                    pw = pw * q % MOD;
                }
            }
            for (int k = 0; k <= n; k++) dst[k] = (int)(run[k] % MOD);
        }
        (void)heavy;
    }
};

static int solveBlocks(const Query &q, const PrefixSet &ps) {
    int qmax = q.m[0] - 1;
    if (qmax > MAXM - 1) qmax = MAXM - 1;
    if (qmax < q.c - 1) return 0;

    const int n = q.n;
    const int *m = &q.m[0];
    long long acc = 0;
    int lo = 1;
    while (lo <= qmax) {
        long long coef[MAXN + 1];
        int deg = 0;
        coef[0] = 1;
        int qend = qmax;
        bool dead = false;
        for (int j = 0; j < n; j++) {
            int L = (m[j] - 1) / lo;
            if (L == 0) { dead = true; break; }
            int hi = (m[j] - 1) / L;
            if (hi < qend) qend = hi;
            long long a = (long long)L * m[j] % MOD;
            long long tri = (long long)L * (L + 1) / 2 % MOD;
            long long b = (MOD - tri) % MOD;
            coef[deg + 1] = 0;
            for (int k = deg + 1; k >= 1; k--)
                coef[k] = (a * coef[k] + b * coef[k - 1]) % MOD;
            coef[0] = a * coef[0] % MOD;
            deg++;
        }
        if (dead) break;
        long long contrib = 0;
        const int *hiP = &ps.S[(size_t)qend * ps.stride];
        const int *loP = &ps.S[(size_t)(lo - 1) * ps.stride];
        for (int k = 0; k <= deg; k++) {
            if (!coef[k]) continue;
            int d = hiP[k] - loP[k];
            if (d < 0) d += MOD;
            contrib += coef[k] * d;
            if (contrib > (long long)MOD * MOD) contrib %= MOD;
        }
        acc += contrib % MOD;
        if (acc > (long long)MOD * MOD) acc %= MOD;
        lo = qend + 1;
    }
    return (int)(acc % MOD);
}

int main() {
    initGlobal();

    int T;
    if (scanf("%d", &T) != 1) return 0;
    if (T < 0) return 0;
    if (T > 100000) abort();

    vector<Query> qs(T);
    for (int i = 0; i < T; i++) {
        if (scanf("%d %d", &qs[i].n, &qs[i].c) != 2) abort();
        int n = qs[i].n;
        if (n < 1 || n > MAXN) abort();
        if (qs[i].c < 2 || qs[i].c > MAXC) abort();
        qs[i].m.resize(n);
        for (int j = 0; j < n; j++) {
            int v;
            if (scanf("%d", &v) != 1) abort();
            if (v < 1 || v > MAXM) abort();
            qs[i].m[j] = v;
        }
        sort(qs[i].m.begin(), qs[i].m.end());   // 升序后 m[0] 即最小维
    }

    // ---- 按 c 汇总决策 ----
    // W_c 与幂和前缀都是"每个 c 只算一次"的预计算，能否回本取决于该 c 有多少条查询。
    // 代价常数按实测标定（单位 ≈ ns）：
    //   直接枚举：每个 (q, 维) 元素 1.8
    //   分块：每块 (0.5n^2 + 2n + 4) 单位 × 0.67
    //   前缀幂和表：每格 6.0（保守）
    map<int, vector<int> > byC;
    for (int i = 0; i < T; i++) byC[qs[i].c].push_back(i);

    map<int, vector<int> > wCache;
    map<int, PrefixSet> psCache;
    map<int, int> useBlocksOf;
    for (map<int, vector<int> >::iterator cit = byC.begin(); cit != byC.end(); ++cit) {
        int c = cit->first;
        const vector<int> &idx = cit->second;
        int needLimit = 0, nMax = 1;
        double sumCostD = 0, sumCostB = 0;
        for (size_t z = 0; z < idx.size(); z++) {
            const Query &q = qs[idx[z]];
            if (q.n < 2) continue;
            int qmax = q.m[0] - 1;
            if (qmax < q.c - 1 || qmax <= 0) continue;
            if (qmax > MAXM - 1) qmax = MAXM - 1;
            if (qmax > needLimit) needLimit = qmax;
            int n = q.n;
            double sumSqrt = 0;
            for (int j = 0; j < n; j++) sumSqrt += 2.0 * sqrt((double)q.m[j]);
            double nblocks = sumSqrt;
            if (nblocks > qmax) nblocks = qmax;
            sumCostD += 1.8 * (double)qmax * n;
            sumCostB += 0.67 * nblocks * (0.5 * n * n + 2.0 * n + 4.0);
            if (n > nMax) nMax = n;
        }
        // 前缀表每格实测约 6~9ns（按 n 路向量分别写入，缓存局部性差），按保守值计
        double costPrefix = 6.0 * (double)(nMax + 1) * (double)needLimit;
        int ub = (needLimit > 0 && sumCostB + costPrefix < sumCostD) ? 1 : 0;
#if defined(FORCE_BLOCKS)
        ub = (needLimit > 0) ? 1 : 0;
#elif defined(FORCE_DIRECT)
        ub = 0;
#endif
        useBlocksOf[c] = ub;
        wCache[c] = buildW(c, needLimit);
        if (ub) {
            PrefixSet ps;
            ps.build(wCache[c], nMax);
            psCache[c].S.swap(ps.S);
            psCache[c].n = ps.n;
            psCache[c].stride = ps.stride;
            psCache[c].limit = ps.limit;
        }
    }

    map<pair<int, vector<int> >, int> memo;
    string out;
    out.reserve((size_t)T * 8);
    char buf[32];

    for (int i = 0; i < T; i++) {
        Query &q = qs[i];
        int ans;
        pair<int, vector<int> > key(q.c, q.m);
        map<pair<int, vector<int> >, int>::iterator mit = memo.find(key);
        if (mit != memo.end()) {
            ans = mit->second;
        } else if (q.n == 1) {
            ans = binomSmall(q.m[0], q.c);        // 一维：任意 c 个不同点必共线
        } else {
            int qmax = q.m[0] - 1;
            if (qmax < q.c - 1 || qmax <= 0) {
                ans = 0;                          // F 全为 0（q 上界不够）
            } else {
                const vector<int> &W = wCache[q.c];
                if (useBlocksOf[q.c] && psCache.count(q.c)) {
                    ans = solveBlocks(q, psCache[q.c]);
                } else {
                    ans = solveDirect(q, W);
                }
            }
        }
        memo[key] = ans;
        int len = snprintf(buf, sizeof(buf), "%d", ans);
        out.append(buf, len);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
