// UOJ #167 【UR #11】元旦老人与汉诺塔
// 标准 IO。统计长度 <= m 的合法移动序列条数，使状态 S 变为 T，模 998244353。
//
// 递归思想：按最大盘 i 的移动把过程切片。盘 i 每次移动时，盘 1..i-1 必须
// 全叠在唯一的一根“第三根”柱上；两次移动之间小塔做一次自由的塔->塔搬运。
// 于是 level i 的计数只依赖 level i-1 的四类量：
//   F   : A 前缀 -> B 前缀
//   XA  : A 前缀 -> 塔 c        (c=1,2,3)
//   YB  : 塔 c  -> B 前缀       (c=1,2,3)
//   M   : 塔 p  -> 塔 q         (同柱/异柱两种，按对称性)
// 盘 i 移动段 = 6 状态自动机（状态 =(盘 i 柱, 小塔柱)，两者必不同），
// 每步代价 >= 1，可按花费递增做 DP（代价维是 DAG）。
#include <cstdio>
#include <cstring>
#include <cstdlib>

static const int MOD = 998244353;
static const int MAXM = 128;
static const unsigned long long LIM = 1ULL << 62;

int n, m;
int A[105], B[105];

int pw2[MAXM];
int inv3 = 332748118;  // 3^{-1} mod 998244353

struct Poly {
    int v[MAXM];
};

static Poly F, XA[4], YB[4], Msame, Mdiff;
static Poly nF, nXA[4], nYB[4], nMsame, nMdiff;

// K3 上长度 l 的走法数：a -> b
static inline int walks(int a, int b, int l) {
    long long sg = (l & 1) ? (MOD - 1) : 1;
    long long t;
    if (a == b) t = (pw2[l] + 2LL * sg) % MOD;
    else        t = (pw2[l] - sg + MOD) % MOD;
    return (int)(t * (long long)inv3 % MOD);
}

static inline void pushe(unsigned long long &t, unsigned long long prod) {
    t += prod;
    if (t >= LIM) t = t % MOD;
}

// 盘 a->b 的 6 状态自动机；init[c] = E(i-1, s, 塔c)，endp[c] = E(i-1, 塔c, t)
static void runAuto(int a, int b, const Poly init[4], const Poly endp[4],
                    const Poly &psame, const Poly &pdiff, Poly &out) {
    static unsigned long long dp[9][MAXM];  // 状态索引 (p-1)*3+(c-1)，p==c 的三格空置
    static unsigned long long res[MAXM];
    static int nzS[MAXM], wS[MAXM], nzD[MAXM], wD[MAXM];
    static int cntE[4], nzE[4][MAXM], wE[4][MAXM];

    memset(dp, 0, sizeof(dp));
    memset(res, 0, sizeof(res));

    // 初始：盘 i 尚未移动，状态 =(盘 i 柱 a, 小塔柱 c)，c != a
    for (int c = 1; c <= 3; ++c)
        if (c != a) {
            int s2 = (a - 1) * 3 + (c - 1);
            for (int l = 0; l <= m; ++l) dp[s2][l] = (unsigned long long)init[c].v[l];
        }

    int cS = 0, cD = 0;
    for (int l = 0; l <= m; ++l) if (psame.v[l]) { nzS[cS] = l; wS[cS] = psame.v[l]; ++cS; }
    for (int l = 0; l <= m; ++l) if (pdiff.v[l]) { nzD[cD] = l; wD[cD] = pdiff.v[l]; ++cD; }
    for (int c = 1; c <= 3; ++c) {
        cntE[c] = 0;
        for (int l = 0; l <= m; ++l)
            if (endp[c].v[l]) { nzE[c][cntE[c]] = l; wE[c][cntE[c]] = endp[c].v[l]; ++cntE[c]; }
    }

    for (int l = 0; l <= m; ++l) {
        int lim = m - l;
        for (int s = 0; s < 9; ++s) {
            unsigned long long raw = dp[s][l];
            if (!raw) continue;
            int v = (int)(raw % (unsigned long long)MOD);
            int p = s / 3 + 1, c = s % 3 + 1;
            int p2 = 6 - p - c;  // 盘 i 移向的第三根柱
            if (p2 == b) {       // 这一步是盘 i 的最后一步：此后小塔自由走到 t'
                int ke = cntE[c];
                for (int t = 0; t < ke; ++t) {
                    int nc = l + 1 + nzE[c][t];
                    if (nc > m) break;
                    pushe(res[nc], (unsigned long long)v * (unsigned long long)wE[c][t]);
                }
            }
            {
                int s2 = (p2 - 1) * 3 + (c - 1);
                for (int t = 0; t < cS; ++t) {
                    int nc = l + 1 + nzS[t];
                    if (nc > m) break;
                    pushe(dp[s2][nc], (unsigned long long)v * (unsigned long long)wS[t]);
                }
            }
            if (lim >= 1) {
                int s2 = (p2 - 1) * 3 + (p - 1);
                for (int t = 0; t < cD; ++t) {
                    int nc = l + 1 + nzD[t];
                    if (nc > m) break;
                    pushe(dp[s2][nc], (unsigned long long)v * (unsigned long long)wD[t]);
                }
            }
        }
    }

    for (int l = 0; l <= m; ++l) out.v[l] = (int)(res[l] % (unsigned long long)MOD);
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (n < 1) n = 1;
    for (int i = 1; i <= n; ++i) if (scanf("%d", &A[i]) != 1) return 0;
    for (int i = 1; i <= n; ++i) if (scanf("%d", &B[i]) != 1) return 0;
    if (m >= MAXM - 1) m = MAXM - 2;
    if (m < 0) m = 0;

    pw2[0] = 1;
    for (int i = 1; i <= m + 1 && i < MAXM; ++i) pw2[i] = (int)(2LL * pw2[i - 1] % MOD);

    // level 1
    for (int l = 0; l <= m; ++l) {
        F.v[l] = walks(A[1], B[1], l);
        Msame.v[l] = walks(1, 1, l);
        Mdiff.v[l] = walks(1, 2, l);
    }
    for (int c = 1; c <= 3; ++c)
        for (int l = 0; l <= m; ++l) {
            XA[c].v[l] = walks(A[1], c, l);
            YB[c].v[l] = walks(c, B[1], l);
        }

    for (int i = 2; i <= n; ++i) {
        int a = A[i], b = B[i];
        Poly init[4], endp[4];

        // F: A 前缀 -> B 前缀
        for (int c = 1; c <= 3; ++c) { init[c] = XA[c]; endp[c] = YB[c]; }
        runAuto(a, b, init, endp, Msame, Mdiff, nF);
        if (a == b)
            for (int l = 0; l <= m; ++l) {
                int t = nF.v[l] + F.v[l];
                if (t >= MOD) t -= MOD;
                nF.v[l] = t;
            }

        // XA[Q]: A 前缀 -> 塔 Q
        for (int Q = 1; Q <= 3; ++Q) {
            for (int c = 1; c <= 3; ++c) {
                init[c] = XA[c];
                endp[c] = (c == Q) ? Msame : Mdiff;
            }
            runAuto(a, Q, init, endp, Msame, Mdiff, nXA[Q]);
            if (a == Q)
                for (int l = 0; l <= m; ++l) {
                    int t = nXA[Q].v[l] + XA[Q].v[l];
                    if (t >= MOD) t -= MOD;
                    nXA[Q].v[l] = t;
                }
        }

        // YB[P]: 塔 P -> B 前缀
        for (int P = 1; P <= 3; ++P) {
            for (int c = 1; c <= 3; ++c) {
                init[c] = (c == P) ? Msame : Mdiff;
                endp[c] = YB[c];
            }
            runAuto(P, b, init, endp, Msame, Mdiff, nYB[P]);
            if (P == b)
                for (int l = 0; l <= m; ++l) {
                    int t = nYB[P].v[l] + YB[P].v[l];
                    if (t >= MOD) t -= MOD;
                    nYB[P].v[l] = t;
                }
        }

        // M 同柱：塔1 -> 塔1
        for (int c = 1; c <= 3; ++c) {
            init[c] = (c == 1) ? Msame : Mdiff;
            endp[c] = (c == 1) ? Msame : Mdiff;
        }
        runAuto(1, 1, init, endp, Msame, Mdiff, nMsame);
        for (int l = 0; l <= m; ++l) {
            int t = nMsame.v[l] + Msame.v[l];
            if (t >= MOD) t -= MOD;
            nMsame.v[l] = t;
        }

        // M 异柱：塔1 -> 塔2
        for (int c = 1; c <= 3; ++c) {
            init[c] = (c == 1) ? Msame : Mdiff;  // 塔1 -> 塔c
            endp[c] = (c == 2) ? Msame : Mdiff;  // 塔c -> 塔2
        }
        runAuto(1, 2, init, endp, Msame, Mdiff, nMdiff);

        F = nF; Msame = nMsame; Mdiff = nMdiff;
        for (int c = 1; c <= 3; ++c) { XA[c] = nXA[c]; YB[c] = nYB[c]; }
    }

    int ans = 0;
    for (int l = 0; l <= m; ++l) {
        ans += F.v[l];
        if (ans >= MOD) ans -= MOD;
    }
    printf("%d\n", ans);
    return 0;
}
