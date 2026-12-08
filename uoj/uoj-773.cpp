// UOJ #773. 【CSP-S 2022】假期计划
// 每次行程最多转车 k 次  <=>  两点间最短路边数 <= k+1
// 做法：以每个点为源做深度截断 k+1 的 BFS 得可达位图；对每个景点 v 取
// "家可达且 v 可达" 的分数前 5 名作为前驱候选；枚举中间两个景点 B、C
// (需 B、C 互相可达)，在候选表里枚举 A、D 并检查四者互不相同，取最大和。
#include <cstdio>
#include <cstring>
#include <algorithm>
#include <cstdint>

typedef long long ll;
typedef uint64_t u64;

static const int MAXN = 2505;
static const int MAXE = 2 * 10005 + 5;
static const int MAXW = (MAXN + 63) / 64;   // 40 个 64 位字

static int n, m, k;
static ll sc[MAXN];

// 邻接表（链式前向星）
static int head[MAXN], nxt[MAXE], to[MAXE], ecnt;

// 可达位图：reacb[u] 的第 v 位为 1 表示 dist(u,v) <= k+1
static u64 reacb[MAXN][MAXW];
static int dist[MAXN];
static int qbuf[MAXN];
static int touched[MAXN];

// 每个景点 v 的前驱候选（分数降序，最多 5 个）
static int csz[MAXN];
static int cid[MAXN][8];
static ll  cval[MAXN][8];

static inline int  bit_get(int u, int v) { return (int)((reacb[u][v >> 6] >> (v & 63)) & 1ULL); }

static void bfs(int s, u64 *out) {
    int tc = 0, qh = 0, qt = 0;
    int lim = k + 1;
    dist[s] = 0;
    touched[tc++] = s;
    qbuf[qt++] = s;
    while (qh < qt) {
        int u = qbuf[qh++];
        int du = dist[u];
        if (du == lim) continue;
        for (int ei = head[u]; ei != -1; ei = nxt[ei]) {
            int v = to[ei];
            if (dist[v] < 0) {
                dist[v] = du + 1;
                touched[tc++] = v;
                qbuf[qt++] = v;
            }
        }
    }
    for (int i = 0; i < tc; ++i) {
        int x = touched[i];
        out[x >> 6] |= (u64)1 << (x & 63);
    }
    for (int i = 0; i < tc; ++i) dist[touched[i]] = -1;
}

int main() {
    if (scanf("%d %d %d", &n, &m, &k) != 3) return 0;
    for (int i = 2; i <= n; ++i) {
        long long x;
        if (scanf("%lld", &x) != 1) return 0;
        sc[i] = x;
    }
    std::memset(head, -1, sizeof(head));
    ecnt = 0;
    for (int i = 0; i < m; ++i) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) return 0;
        to[ecnt] = y; nxt[ecnt] = head[x]; head[x] = ecnt++;
        to[ecnt] = x; nxt[ecnt] = head[y]; head[y] = ecnt++;
    }

    std::memset(dist, 0xFF, sizeof(dist));   // 全 -1

    for (int s = 1; s <= n; ++s) bfs(s, reacb[s]);

    for (int v = 2; v <= n; ++v) {
        csz[v] = 0;
        for (int u = 2; u <= n; ++u) {
            if (u == v) continue;
            if (!bit_get(1, u)) continue;      // 家 -> u 合格
            if (!bit_get(v, u)) continue;      // u -> v 合格
            ll val = sc[u];
            int p = csz[v];
            while (p > 0 && cval[v][p - 1] < val) {
                cval[v][p] = cval[v][p - 1];
                cid[v][p]  = cid[v][p - 1];
                --p;
            }
            if (p >= 5) { csz[v] = 5; continue; }
            cval[v][p] = val;
            cid[v][p]  = u;
            if (csz[v] < 5) ++csz[v];
            if (csz[v] > 5) csz[v] = 5;
        }
        if (csz[v] > 5) csz[v] = 5;
    }

    ll best = 0;
    int has = 0;
    for (int B = 2; B <= n; ++B) {
        if (csz[B] == 0) continue;
        for (int C = 2; C <= n; ++C) {
            if (C == B || csz[C] == 0) continue;
            if (!bit_get(B, C)) continue;      // B -> C 合格
            ll base = sc[B] + sc[C];
            for (int i = 0; i < csz[B]; ++i) {
                int a = cid[B][i];
                if (a == C) continue;
                // 剪枝：当前 A 叠加 D 的最大可能值已不可能更优
                if (has && base + cval[B][i] + cval[C][0] <= best) break;
                for (int j = 0; j < csz[C]; ++j) {
                    int d = cid[C][j];
                    if (d == B || d == a) continue;
                    ll sum = base + cval[B][i] + cval[C][j];
                    if (!has || sum > best) { best = sum; has = 1; }
                    break;                     // 降序，第一个合法的 D 就是该 A 下的最优
                }
            }
        }
    }

    printf("%lld\n", best);
    return 0;
}
