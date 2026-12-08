// UOJ #466 【ZJOI2019】麻将
// 13 张起手 + 随机排列，求最早胡牌巡目 X 的期望 mod 998244353（标准 IO，无 SPJ）
// E[X] = sum_{k>=0} P(X>k) = sum_{k=0}^{4n-13} cnt_k / C(4n-13, k)
// cnt_k = 从剩余牌中取 k 张、与起手 13 张并起来仍是「不含胡的 14 张子集」的取法数。
//
// 关键：判「是否存在 14 张子集 = 4 面子 + 1 将 / 7 个不同对子」。
// 面子/将用 DP：处理到第 i 种牌，状态 (a,b) = 已在 i-2 / i-1 起手的顺子数（b 待用到 i+1），
// m = 面子数，p = 将是否已用。对某个牌集前缀，把「每个 (a,b,p) 能取到的最大 m」整张表
// 作为状态 —— 这是牌集的确定性函数（取 max 合法，因为转移对 m 单调），BFS 得 258 张表，
// 再乘上 q = 有 >=2 张的不同牌种数（封顶 7，判七对子）即得有限自动机。
// 然后按牌种做多项式 DP：dp[state][k] = 取 k 张额外牌且始终未胡的方案数。
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <map>
#include <string>

static const int MOD = 998244353;
static const int MAXN = 105;
static const int NS = 6000;     // 自动机状态数（实测 2774）
static const int MAXK = 396;    // 4n-13 <= 387
static const int UNR = 255;

static int ids[5][5];
static int nsl = 0;

static int n, c0[MAXN], remc[MAXN];

static unsigned char stVal[NS][30];   // 表 15*2，UNR = 不可达
static int stQ[NS];
static int nxtG[NS][5];               // 一般位置（可起顺子）
static int nxtR[NS][5];               // 末尾两位（禁止起顺子）
static int nstate = 0;

static int dp[NS][MAXK];
static int ndp[NS][MAXK];
static int lo[NS], hi[NS], nlo[NS], nhi[NS];

static int idOf(const unsigned char *tab, int q) {
    static std::map<std::string, int> mp;
    char key[32];
    memcpy(key, tab, 30);
    key[30] = (char)q;
    std::string s(key, 31);
    std::map<std::string, int>::iterator it = mp.find(s);
    if (it != mp.end()) return it->second;
    int id = nstate++;
    memcpy(stVal[id], tab, 30);
    stQ[id] = q;
    mp[s] = id;
    return id;
}

// 给定表与下一牌种的张数 c，返回下一状态；已胡返回 -1
static int step(const unsigned char *tab, int q, int c, int maxS) {
    unsigned char nt[30];
    memset(nt, UNR, 30);
    for (int a = 0; a < 5; ++a)
        for (int b = 0; b + a <= 4; ++b) {
            int ia = ids[a][b];
            for (int p = 0; p < 2; ++p) {
                int mv = tab[ia * 2 + p];
                if (mv == UNR) continue;
                int el = (p == 0) ? 1 : 0;
                for (int e = 0; e <= el; ++e)
                    for (int s = 0; s <= maxS; ++s) {
                        int base = a + b + s + 2 * e;
                        if (base > c) break;
                        int m0 = mv + s; if (m0 > 4) m0 = 4;
                        int need = 4 - m0; if (need < 0) need = 0;
                        int avail = (c - base) / 3;
                        int maxt = avail < need ? avail : need;
                        int ib = ids[b][s];
                        if (ib < 0) continue;
                        for (int t = 0; t <= maxt; ++t) {
                            int m1 = m0 + t; if (m1 > 4) m1 = 4;
                            int p1 = p + e;
                            int slot = ib * 2 + p1;
                            if (nt[slot] == UNR || nt[slot] < (unsigned char)m1)
                                nt[slot] = (unsigned char)m1;
                        }
                    }
            }
        }
    // 胡判定：形 (0,0)（无未完成的顺子）且 4 个完整面子 + 1 个将
    {
        int s00 = ids[0][0];
        if (nt[s00 * 2 + 1] != UNR && nt[s00 * 2 + 1] >= 4) return -1;
    }
    int q1 = q + (c >= 2 ? 1 : 0);
    if (q1 >= 7) return -1;                                       // 七对子 -> 胡
    return idOf(nt, q1);
}

static int Cbin[5][5];

static long long pw(long long x, long long e) {
    long long r = 1;
    while (e > 0) {
        if (e & 1) r = r * x % MOD;
        x = x * x % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) c0[i] = 0;
    for (int i = 0; i < 13; ++i) {
        int w, t;
        if (scanf("%d %d", &w, &t) != 2) return 0;
        ++c0[w];
    }
    for (int i = 1; i <= n; ++i) remc[i] = 4 - c0[i];

    for (int i = 0; i < 5; ++i) for (int j = 0; j < 5; ++j) ids[i][j] = -1;
    for (int a = 0; a < 5; ++a)
        for (int b = 0; b + a <= 4; ++b) ids[a][b] = nsl++;

    for (int i = 0; i < 5; ++i) {
        Cbin[i][0] = 1;
        for (int j = 1; j <= i; ++j) Cbin[i][j] = Cbin[i - 1][j - 1] + Cbin[i - 1][j];
    }

    // 建立自动机（逐 id 扫描：idOf 只追加，故顺序即拓扑序）
    unsigned char initTab[30];
    memset(initTab, UNR, 30);
    initTab[ids[0][0] * 2 + 0] = 0;
    idOf(initTab, 0);
    for (int st = 0; st < nstate; ++st)
        for (int c = 0; c <= 4; ++c)
        {
            nxtG[st][c] = step(stVal[st], stQ[st], c, 4);
            nxtR[st][c] = step(stVal[st], stQ[st], c, 0);
        }

    int M = 4 * n - 13;

    for (int st = 0; st < nstate; ++st) { lo[st] = 1; hi[st] = 0; }
    memset(dp, 0, sizeof(int) * NS * MAXK);
    dp[0][0] = 1; lo[0] = 0; hi[0] = 0;

    int lastGen = n - 2;   // i <= n-2 才允许起顺子；末尾两种必须为 0
    for (int i = 1; i <= n; ++i) {
        memset(ndp, 0, sizeof(int) * NS * MAXK);
        for (int st = 0; st < nstate; ++st) { nlo[st] = 1; nhi[st] = 0; }
        int restri = (i > lastGen);
        for (int st = 0; st < nstate; ++st) {
            if (lo[st] > hi[st]) continue;
            for (int c = c0[i]; c <= 4; ++c) {
                int add = c - c0[i];
                int nx = restri ? nxtR[st][c] : nxtG[st][c];
                if (nx < 0) continue;                    // 已胡，丢弃
                int coef = Cbin[remc[i]][add];
                if (!coef) continue;
                int *src = dp[st];
                int *dst = ndp[nx];
                for (int k = lo[st]; k <= hi[st] && k + add <= M; ++k) {
                    int v = src[k];
                    if (!v) continue;
                    int nv = (int)(dst[k + add] + (long long)v * coef % MOD);
                    if (nv >= MOD) nv -= MOD;
                    dst[k + add] = nv;
                }
                int l = lo[st] + add, h = hi[st] + add;
                if (h > M) h = M;
                if (l < nlo[nx]) nlo[nx] = l;
                if (h > nhi[nx]) nhi[nx] = h;
            }
        }
        for (int st = 0; st < nstate; ++st) { lo[st] = nlo[st]; hi[st] = nhi[st]; }
        memcpy(dp, ndp, sizeof(int) * NS * MAXK);
    }

    static long long cnt[MAXK];
    for (int k = 0; k <= M; ++k) cnt[k] = 0;
    for (int st = 0; st < nstate; ++st)
        for (int k = 0; k <= M; ++k) if (dp[st][k]) cnt[k] = (cnt[k] + dp[st][k]) % MOD;

    static long long fact[MAXK + 1], invf[MAXK + 1];
    fact[0] = 1;
    for (int i = 1; i <= M; ++i) fact[i] = fact[i - 1] * i % MOD;
    invf[M] = pw(fact[M], MOD - 2);
    for (int i = M; i >= 1; --i) invf[i - 1] = invf[i] * i % MOD;
    long long invFactM = invf[M];

    long long ans = 0;
    for (int k = 0; k <= M; ++k) {
        if (!cnt[k]) continue;
        long long invC = fact[k] * fact[M - k] % MOD * invFactM % MOD;
        ans = (ans + cnt[k] * invC) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
