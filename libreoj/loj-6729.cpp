// LOJ #6729  点双连通生成子图计数
//
// 做法（集合幂级数 = ranked zeta transform + 按割点编号顺序逐点剥离）：
//   记 F_i[S] = G[S] 的连通生成子图中，所有割点都 > i 的方案数。
//   F_{-1}[S] = c[S]（连通生成子图数，对 g[S]=2^{e(S)} 做集合幂级数 log 得到）；
//   F_{n-1}[V] 就是答案（连通且无割点 = 点双连通）。
//   由 F_{i-1} 推 F_i：把 i 当"根"，取出含 i 的项、去掉 i 后取 log（= 单个块），再放回；
//   不含 i 的项原样下传。这正好是"连通图 = 以 i 为根的若干块的集合"的指数公式。
//
// 集合幂级数的乘法在"秩化 zeta 变换"下变成逐点形式幂级数乘法，于是 log 可以逐点做。
// 复杂度 O(n^3 2^n)（本实现约 4e8 次模乘，n=18 实测 0.6s 左右）。
#include <bits/stdc++.h>
using namespace std;

static const int MOD = 998244353;
static const int MAXN = 18;
static const int MAXS = 1 << MAXN;          // 262144

static int n, m;
static int adjMask[MAXN];

static unsigned int F[MAXS][MAXN + 2];      // F[S][d] = 秩为 d 的系数（0..n+1）
static int pcnt[MAXS];
static int invTab[MAXN + 2];
static int bTab[MAXN + 2];                  // log 的中间量：b[i] = (i+1)*[x^{i+1}]log
static int pow2Tab[MAXN * (MAXN - 1) / 2 + 2];

// 就地求 log（形式幂级数，常数项隐含为 1，a[0] 不读不写）。
// 由 A*(log A)' = A' 得 b[i] = (i+1)a[i+1] - sum_{j<i} b[j]a[i-j]，再 a[i] = b[i-1]/i。
static void logSeries(unsigned int *a, int s) {
    for (int i = 0; i < s; i++) {
        unsigned long long acc = 0;
        for (int j = 0; j < i; j++) acc += (unsigned long long)bTab[j] * a[i - j];
        acc %= MOD;
        long long v = (long long)a[i + 1] * (i + 1) % MOD - (long long)acc;
        v %= MOD;
        if (v < 0) v += MOD;
        bTab[i] = (int)v;
    }
    for (int i = 0; i < s; i++)
        a[i + 1] = (unsigned int)((long long)bTab[i] * invTab[i + 1] % MOD);
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 0; i < m; i++) {
        int u, v;
        if (scanf("%d %d", &u, &v) != 2) return 0;
        --u; --v;
        adjMask[u] |= 1 << v;
        adjMask[v] |= 1 << u;
    }

    const int N = 1 << n;
    const int maxE = n * (n - 1) / 2;

    invTab[1] = 1;
    for (int i = 2; i <= n + 1; i++)
        invTab[i] = (int)((long long)(MOD - MOD / i) * invTab[MOD % i] % MOD);
    pow2Tab[0] = 1;
    for (int i = 1; i <= maxE; i++) pow2Tab[i] = (int)(2LL * pow2Tab[i - 1] % MOD);
    pcnt[0] = 0;
    for (int S = 1; S < N; S++) pcnt[S] = pcnt[S >> 1] + (S & 1);

    // 初始：g[S] = 2^{e(S)}，放在秩 |S| 上
    for (int S = 1; S < N; S++) {
        int e2 = 0;
        for (int j = 0; j < n; j++)
            if ((S >> j) & 1) e2 += pcnt[adjMask[j] & S];
        F[S][pcnt[S]] = (unsigned int)pow2Tab[e2 >> 1];
    }

    // 秩化子集 zeta 变换
    for (int half = 1; half < N; half <<= 1)
        for (int l = 0; l < N; l += half << 1)
            for (int j = l; j < l + half; j++)
                for (int d = 1; d <= n; d++) {
                    unsigned int x = F[j + half][d] + F[j][d];
                    if (x >= MOD) x -= MOD;
                    F[j + half][d] = x;
                }

    // 一次 log ：得到连通生成子图数
    for (int S = 1; S < N; S++) logSeries(F[S], n);

    // 逐点剥离 bit = vertex 0,1,...,n-1（顺序其实任意，见 notes）
    for (int bhalf = 1; bhalf < N; bhalf <<= 1) {
        for (int l = 0; l < N; l += bhalf << 1) {
            for (int j = l; j < l + bhalf; j++) {
                unsigned int *P = F[j + bhalf];
                unsigned int *Q = F[j];
                for (int d = 1; d <= n + 1; d++) {          // 作差：只留"含该 bit"的项
                    unsigned int x = P[d] + MOD - Q[d];
                    if (x >= MOD) x -= MOD;
                    P[d] = x;
                }
                logSeries(P + 1, n);                        // 去掉该点后取 log（秩左移一位）
                for (int d = 1; d <= n + 1; d++) {
                    unsigned int x = P[d] + Q[d];
                    if (x >= MOD) x -= MOD;
                    P[d] = x;
                }
            }
        }
    }

    // 逆 zeta 变换
    for (int half = 1; half < N; half <<= 1)
        for (int l = 0; l < N; l += half << 1)
            for (int j = l; j < l + half; j++)
                for (int d = 1; d <= n; d++) {
                    unsigned int x = F[j + half][d] + MOD - F[j][d];
                    if (x >= MOD) x -= MOD;
                    F[j + half][d] = x;
                }

    printf("%u\n", F[N - 1][n]);
    return 0;
}
