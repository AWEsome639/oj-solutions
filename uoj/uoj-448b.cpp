// UOJ #448 【集训队作业2018】人类的本质
// 题解路线（yhx-12243 / OI-transit）：
//   n <= 1e7  -> 线性筛 O(n)
//   n >  1e7  -> 洲阁筛 EES（记忆化单点递归，等价 min-25 去掉 DP），O(n^{3/4}/log n * k)
// 关键恒等式：
//   f(p)   = p^{k+1} - (p-1)^{k+1} = sum_{j=0}^{k} (-1)^{k-j} C(k+1,j) p^j
//   f(p^e) = p^e*(p^{ek} - (p^e-1)^k) + sum_{m=1}^{e} p^{e-m}*((p^e-p^{m-1})^k - (p^e-p^m)^k)
//   f(p^{e+1}) = p^k*f(p^e) + (p-1)*p^e*(p^{(e+1)k} - (p^{e+1}-1)^k)   [纯幂递推]
// 读法（被官方样例二钉死）：i 固定，C 重复 k 次独立取 x in [1,i]。
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>

typedef long long ll;
static const int MOD = 1000000007;
// 两分支接缝：n <= SEAM 走线性筛。1e7 时数组 3*4*1e7 = 120 MB。
static const int SEAM = 10000000;

static int n, K;

static inline int pw(int b, ll e, ll c = 1) {
    b %= MOD;
    for (; e; e >>= 1, b = (int)((ll)b * b % MOD))
        if (e & 1) c = c * b % MOD;
    return (int)c;
}
static inline int reduce(ll x) { x %= MOD; if (x < 0) x += MOD; return (int)x; }

// ============================== 分支 A：线性筛 ==============================
namespace lin {
    std::vector<int> spf;   // 最小素因子的 1-based 下标，0 表示未定/素数
    std::vector<int> rest;  // i / p_min^{v_p(i)}（去掉全部最小素因子后的余部）
    std::vector<int> fv;    // f(i)
    std::vector<int> pr, pwK;   // 素数表 / p^K

    void run() {
        spf.assign((size_t)n + 1, 0);
        rest.assign((size_t)n + 1, 1);
        fv.assign((size_t)n + 1, 0);
        fv[1] = 1;
        pr.reserve((size_t)n / 10 + 16);
        pwK.reserve((size_t)n / 10 + 16);
        for (int i = 2; i <= n; ++i) {
            if (!spf[i]) {                       // i 是素数：f(i) = i^{k+1}-(i-1)^{k+1}
                pr.push_back(i);
                spf[i] = (int)pr.size();
                pwK.push_back(pw(i, K));
                fv[i] = reduce((ll)pw(i, (ll)K + 1) - pw(i - 1, (ll)K + 1));
                rest[i] = 1;
            }
            const int si = spf[i];
            for (int j = 1; j <= si; ++j) {
                ll v = (ll)i * pr[j - 1];
                if (v > n) break;
                const int vv = (int)v;
                spf[vv] = j;
                if (j < si) {                    // p_j < spf(i)：p_j 是新素数，f 直接乘
                    rest[vv] = i;
                    fv[vv] = (int)((ll)fv[i] * fv[pr[j - 1]] % MOD);
                } else {                         // p_j == spf(i)：v 的最小素因子幂次 +1
                    const int p = pr[j - 1];
                    rest[vv] = rest[i];
                    if (rest[i] == 1) {          // i = p^e，用纯幂递推，零除法
                        ll t = reduce((ll)pw(vv, K) - pw(vv - 1, K));
                        fv[vv] = (int)(((ll)pwK[j - 1] * fv[i] + (ll)i * (p - 1) % MOD * t) % MOD);
                    } else {                     // f(p^{e+1} m) = f(p^{e+1}) * f(m)
                        fv[vv] = (int)((ll)fv[rest[i]] * fv[vv / rest[i]] % MOD);
                    }
                }
            }
        }
    }
    void solve() {
        run();
        ll s = 0;
        for (int i = 1; i <= n; ++i) s += fv[i];
        printf("%d\n", (int)(s % MOD));
    }
    void dumpF() {  // 自检用：输出 f(1..n)，供外部模型对拍
        run();
        for (int i = 1; i <= n; ++i) printf("%d%c", fv[i], i == n ? '\n' : ' ');
    }
}

// ============================== 分支 B：洲阁筛 EES ==============================
namespace ees {
    int srn, cnt, W;
    std::vector<int> v;         // 所有 floor(n/i) 的去重升序表，v[1..cnt]
    std::vector<int> fsum;      // fsum[i] = 1 + sum_{p <= v[i]} f(p)
    std::vector<int> g;         // g[i*W+d] = sum_{m<=v[i]} m^d （筛掉合数后）
    std::vector<int> pr;        // 素数 <= srn
    std::vector<std::vector<int> > ux;   // ux[id][e] = f(p^e)
    std::vector<int> fact, finv;
    std::vector<std::vector<int> > ytab; // ytab[d][x] = sum_{m=1}^{x} m^d, x <= K+2

    static inline int ID(int x) { return x <= srn ? x : cnt + 1 - n / x; }
    static inline ll C(int a, int b) {
        if (b < 0 || b > a) return 0;
        return (ll)fact[a] * finv[b] % MOD * finv[a - b] % MOD;
    }

    void smallSieve() {
        const int lim = srn < 2 ? 2 : srn;      // 保证素数表非空（种子项需要）
        std::vector<char> comp((size_t)lim + 1, 0);
        for (int i = 2; i <= lim; ++i) {
            if (!comp[i]) pr.push_back(i);
            for (size_t j = 0; j < pr.size() && (ll)i * pr[j] <= lim; ++j) {
                comp[i * pr[j]] = 1;
                if (i % pr[j] == 0) break;
            }
        }
    }
    void initFac() {
        int M = K + 2;
        fact.assign(M + 1, 1); finv.assign(M + 1, 1);
        for (int i = 1; i <= M; ++i) fact[i] = (int)((ll)fact[i - 1] * i % MOD);
        finv[M] = pw(fact[M], MOD - 2);
        for (int i = M; i >= 1; --i) finv[i - 1] = (int)((ll)finv[i] * i % MOD);
    }
    void initPowSum() {
        int D = K + 2;
        ytab.assign(K + 1, std::vector<int>(D + 1, 0));
        for (int d = 0; d <= K; ++d) {
            ll s = 0;
            for (int x = 1; x <= D; ++x) {
                s += pw(x, d);
                if (s >= MOD) s -= MOD;
                ytab[d][x] = (int)s;
            }
        }
    }
    // sum_{m=1}^{x} m^d，拉格朗日插值（点 0..d+1 上取前缀和）
    int evalSum(int d, int x) {
        if (x <= 0) return 0;
        const int m = d + 1;                 // 多项式次数
        if (x <= m) return ytab[d][x];
        static std::vector<int> pre, suf;
        pre.assign(m + 2, 1); suf.assign(m + 2, 1);
        for (int i = 1; i <= m + 1; ++i) pre[i] = (int)((ll)pre[i - 1] * ((x - (i - 1)) % MOD) % MOD);
        for (int i = m; i >= 0; --i)     suf[i] = (int)((ll)suf[i + 1] * ((x - (i + 0)) % MOD + MOD) % MOD);
        // suf[i] = prod_{j=i}^{m} (x-j)，故 num(i) = pre[i] * suf[i+1]
        ll ret = 0;
        for (int i = 0; i <= m; ++i) {
            ll num = (ll)pre[i] * suf[i + 1] % MOD;
            ll den = (ll)finv[i] * finv[m - i] % MOD;
            ll t = (ll)ytab[d][i] * num % MOD * den % MOD;
            if ((m - i) & 1) ret -= t; else ret += t;
        }
        return reduce(ret);
    }
    void buildV() {
        srn = (int)std::sqrt((double)n);
        while ((ll)(srn + 1) * (srn + 1) <= n) ++srn;
        while ((ll)srn * srn > n) --srn;
        cnt = 2 * srn - (((ll)srn * (srn + 1) > n) ? 1 : 0);
        v.assign(cnt + 1, 0);
        for (int i = 1; i <= srn; ++i) v[i] = i;
        for (int i = 1; i <= srn; ++i) v[cnt - i + 1] = n / i;
    }
    void buildG() {
        W = K + 1;
        g.assign((size_t)(cnt + 1) * W, 0);
        for (int j = 1; j <= cnt; ++j)
            for (int d = 0; d < W; ++d)
                g[(size_t)j * W + d] = evalSum(d, v[j]);
    }
    void sieveG() {
        std::vector<int> pp;
        pp.assign(W, 1);
        for (size_t i = 0; i < pr.size(); ++i) {
            const int p = pr[i];
            if ((ll)p * p > n) break;
            for (int d = 1; d < W; ++d) pp[d] = (int)((ll)pp[d - 1] * p % MOD);
            for (int j = cnt; j >= 1; --j) {
                const int J = v[j];
                if (J / p < p) break;
                const int id2 = ID(J / p);
                const int *gs = &g[(size_t)id2 * W], *gf = &g[(size_t)(p - 1) * W];
                int *gj = &g[(size_t)j * W];
                for (int d = 0; d < W; ++d) {
                    ll t = (ll)pp[d] * ((ll)gs[d] - gf[d]) % MOD;
                    gj[d] = reduce((ll)gj[d] - t);
                }
            }
        }
    }
    void buildFsum() {
        fsum.assign(cnt + 1, 0);
        std::vector<int> bin(K + 1);
        for (int d = 0; d <= K; ++d) bin[d] = (int)C(K + 1, d);
        for (int i = 1; i <= cnt; ++i) {
            ll s = 0;
            const int *gi = &g[(size_t)i * W];
            for (int d = 0; d <= K; ++d) {
                ll t = (ll)gi[d] * bin[d] % MOD;
                if ((K - d) & 1) s -= t; else s += t;
            }
            fsum[i] = reduce(s);
        }
    }
    void buildUx() {
        ux.assign(pr.size(), std::vector<int>());
        for (size_t i = 0; i < pr.size(); ++i) {
            const ll p = pr[i];
            int maxe = 1; ll q = p;
            while (q <= n / p) { q *= p; ++maxe; }
            ux[i].assign((size_t)maxe + 2, 0);
            const int pk = pw((int)p, K);
            ux[i][1] = reduce((ll)pw((int)p, (ll)K + 1) - pw((int)(p - 1), (ll)K + 1));
            ll pj = p;
            for (int e = 1; e <= maxe; ++e) {
                const ll pe1 = pj * p;                       // p^{e+1}
                ll t = reduce((ll)pw((int)(pe1 % MOD), K) - pw((int)((pe1 - 1) % MOD), K));
                ux[i][e + 1] = (int)(((ll)pk * ux[i][e] + (ll)(pj % MOD) * ((p - 1) % MOD) % MOD * t) % MOD);
                pj = pe1;
            }
        }
    }
    int rec(int nn, int id) {
        const int NP = (int)pr.size();
        if (id < NP && nn < pr[id]) return 0;      // 区间内无素数
        if (id && nn < pr[id - 1]) return 0;       // 低于下界（仅 nn=1 时可能）
        ll res = fsum[ID(nn)];
        res -= (id ? fsum[pr[id - 1]] : 1);       // 剥掉 f(1) / 更小素数
        res = reduce(res);
        while (id < NP) {
            const int p = pr[id];
            int r = nn / p;
            if (r < p) break;
            int e = 1;
            while (r >= p) {
                ll add = (ll)rec(r, id + 1) * ux[id][e] % MOD + ux[id][e + 1];
                res += add % MOD;
                if (res >= MOD) res -= MOD;
                r /= p; ++e;
            }
            ++id;
        }
        return (int)res;
    }
    void solve() {
        buildV();
        smallSieve();
        initFac();
        initPowSum();
        buildG();
        sieveG();
        buildFsum();
        buildUx();
        printf("%d\n", (int)((1 + rec(n, 0)) % MOD));
    }
}

int main(int argc, char **argv) {
    if (scanf("%d %d", &n, &K) != 2) return 0;
    int force = 0;                       // 0=自动 1=强制线性筛 2=强制 EES 3=输出 f 值
    if (argc > 1) {
        if (!strcmp(argv[1], "A")) force = 1;
        else if (!strcmp(argv[1], "B")) force = 2;
        else if (!strcmp(argv[1], "F")) force = 3;
    }
    if (n <= 0) { printf("0\n"); return 0; }
    if (force == 3) { lin::dumpF(); return 0; }
    if (force == 1 || (force == 0 && n <= SEAM)) lin::solve(); else ees::solve();
    return 0;
}
