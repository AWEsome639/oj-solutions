// UOJ #351 新年的叶子
// 形态依据：附件解出只有 ex_btree1..4.in/out（无 grader.cpp / 无 xxx.h）
//           => 标准 IO，必须有 main。
//
// 做法（O(n)，全迭代，内存 O(n)）：
//   设直径 D、叶子总数 l。
//   D 偶：中心点 c。以 c 为根，若某一级分支最大深度恰为 D/2，则该分支里所有深度
//         =D/2 的点都是原树叶子（最深即叶子），且是直径端点；把这些分支当成「组」，
//         组大小 s_i = 该分支内深度 D/2 的点点数。直径仍为 D <=> 至少两个不同分组
//         各留有一个未染黑的深度 D/2 叶子。
//   D 奇：中心边 (u,v)，t=(D-1)/2。u 侧距 u 恰为 t 的点 = 组 1，v 侧同理 = 组 2（k=2）。
//         直径仍为 D <=> 两侧都还剩未染黑的端点叶子。
//   统一：组 i 大小 s_i，M=sum s_i，组数 k。T_i = 「除 i 外全部组被染满」的步数，
//   直径变小 <=> 至多一个组有剩 <=> T = min_i T_i。
//   E_rel[min] = M*( sum_i H_{M-s_i} - (k-1) H_M )   （Möbius：|S|>=2 时 max = 染满全部 M 个）
//   不属于任何组的不相关叶子每次白抽，相关叶子命中间隔期望 l/M，故
//   ans = l * ( sum_i H_{M-s_i} - (k-1) H_M )  (mod 998244353)
//
// 用到的类型全部显式 include：<cstdio> stdio, <cstring> memset。

#include <cstdio>
#include <cstring>

#define MAXN 500005

static const int MOD = 998244353;

static int n;
static int degn[MAXN];
static int startp[MAXN + 1];
static int adjv[2 * MAXN];
static int distv[MAXN], parv[MAXN], quev[MAXN];
static int maxdep[MAXN], cntat[MAXN];
static int pathv[MAXN];
static int invv[MAXN], harm[MAXN];
static int sarr[MAXN];
static int stv[MAXN], stp[MAXN], std_[MAXN], stb[MAXN];

/* ---------- 快速读入 ---------- */
static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static int readch(void) {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}
static int readInt(void) {
    int c = readch();
    int x = 0;
    while (c != -1 && (c < '0' || c > '9')) c = readch();
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = readch(); }
    return x;
}

/* ---------- BFS：返回距 src 最远点，distv/parv 留档 ---------- */
static int bfs(int src) {
    int i;
    for (i = 1; i <= n; ++i) distv[i] = -1;
    int qh = 0, qt = 0;
    quev[qt++] = src;
    distv[src] = 0;
    parv[src] = 0;
    int best = src;
    while (qh < qt) {
        int u = quev[qh++];
        if (distv[u] > distv[best]) best = u;
        int e;
        for (e = startp[u]; e < startp[u + 1]; ++e) {
            int v = adjv[e];
            if (distv[v] == -1) {
                distv[v] = distv[u] + 1;
                parv[v] = u;
                quev[qt++] = v;
            }
        }
    }
    return best;
}

int main(void) {
    n = readInt();
    if (n <= 0) return 0;

    int i, e;
    memset(degn, 0, sizeof(int) * (size_t)(n + 1));
    {
        static int head_[MAXN], nxt_[2 * MAXN], to_[2 * MAXN];
        int ecnt = 0;
        for (i = 1; i <= n; ++i) head_[i] = -1;
        for (i = 0; i < n - 1; ++i) {
            int x = readInt(), y = readInt();
            to_[ecnt] = y; nxt_[ecnt] = head_[x]; head_[x] = ecnt; ++ecnt;
            to_[ecnt] = x; nxt_[ecnt] = head_[y]; head_[y] = ecnt; ++ecnt;
            ++degn[x]; ++degn[y];
        }
        startp[1] = 0;
        for (i = 1; i <= n; ++i) startp[i + 1] = startp[i] + degn[i];
        {
            static int cur[MAXN + 1];
            for (i = 1; i <= n; ++i) cur[i] = startp[i];
            for (i = 1; i <= n; ++i) {
                int t;
                for (t = head_[i]; t != -1; t = nxt_[t]) adjv[cur[i]++] = to_[t];
            }
        }
    }

    int leaves = 0;
    for (i = 1; i <= n; ++i) if (degn[i] == 1) ++leaves;

    int A = bfs(1);
    int B = bfs(A);
    int D = distv[B];
    {
        int cnt = 0, cur = B;
        while (cur != 0) { pathv[cnt++] = cur; cur = parv[cur]; }
        int lo = 0, hi = cnt - 1;
        while (lo < hi) { int t = pathv[lo]; pathv[lo] = pathv[hi]; pathv[hi] = t; ++lo; --hi; }
    }

    int scnt = 0;
    long long M = 0;
    int k;

    if (D % 2 == 0) {
        int c = pathv[D / 2];
        int target = D / 2;
        int branchId, nbcount = 0;
        for (e = startp[c]; e < startp[c + 1]; ++e) ++nbcount;
        for (branchId = 0; branchId < nbcount; ++branchId) { maxdep[branchId] = 0; cntat[branchId] = 0; }
        {
            int top = 0;
            branchId = 0;
            for (e = startp[c]; e < startp[c + 1]; ++e, ++branchId) {
                stv[top] = adjv[e]; stp[top] = c; std_[top] = 1; stb[top] = branchId; ++top;
            }
            while (top > 0) {
                --top;
                int v = stv[top], p = stp[top], d = std_[top], b = stb[top];
                if (d > maxdep[b]) maxdep[b] = d;
                if (d == target) ++cntat[b];
                int ee;
                for (ee = startp[v]; ee < startp[v + 1]; ++ee) {
                    int w = adjv[ee];
                    if (w == p) continue;
                    stv[top] = w; stp[top] = v; std_[top] = d + 1; stb[top] = b; ++top;
                }
            }
        }
        branchId = 0;
        for (e = startp[c]; e < startp[c + 1]; ++e, ++branchId) {
            if (maxdep[branchId] == target && cntat[branchId] > 0) {
                sarr[scnt] = cntat[branchId];
                M += cntat[branchId];
                ++scnt;
            }
        }
        k = scnt;
    } else {
        int t = (D - 1) / 2;
        int u = pathv[t], v = pathv[t + 1];
        int side;
        for (side = 0; side < 2; ++side) {
            int root = (side == 0) ? u : v;
            int banned = (side == 0) ? v : u;
            int cntx = 0, top = 0;
            stv[top] = root; stp[top] = 0; std_[top] = 0; ++top;
            while (top > 0) {
                --top;
                int x = stv[top], p = stp[top], d = std_[top];
                if (d == t) { ++cntx; continue; }
                int ee;
                if (d >= t) continue;
                for (ee = startp[x]; ee < startp[x + 1]; ++ee) {
                    int w = adjv[ee];
                    if (w == p || w == banned) continue;
                    stv[top] = w; stp[top] = x; std_[top] = d + 1; ++top;
                }
            }
            sarr[scnt] = cntx;
            M += cntx;
            ++scnt;
        }
        k = 2;
    }

    /* H_0..H_M 与阶乘逆元式逆元 */
    invv[1] = 1;
    for (i = 2; i <= (int)M; ++i) {
        invv[i] = (int)((long long)(MOD - MOD / i) * invv[MOD % i] % MOD);
    }
    harm[0] = 0;
    for (i = 1; i <= (int)M; ++i) {
        int h = harm[i - 1] + invv[i];
        if (h >= MOD) h -= MOD;
        harm[i] = h;
    }

    long long acc = 0;
    for (i = 0; i < scnt; ++i) {
        acc += harm[(int)(M - sarr[i])];
        if (acc >= (long long)MOD * MOD) acc %= MOD;
    }
    acc %= MOD;
    long long sub = (long long)((k - 1) % MOD) * harm[(int)M] % MOD;
    acc = ((acc - sub) % MOD + MOD) % MOD;
    long long ans = (long long)leaves % MOD * acc % MOD;

    printf("%d\n", (int)ans);
    return 0;
}
