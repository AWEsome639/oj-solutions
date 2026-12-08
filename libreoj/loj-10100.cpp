// LOJ #10100 「一本通 3.6 练习 1」网络
// 原题：CEOI 1996（同 POJ 1144 / UVA 315 "Network"）
//
// 题意：给一个无向图（按题面连通），若删去某个地点（及其所有线缆）后，
//       其余地点不再两两可达，则该地点称为「灾区」。求灾区个数，即割点数。
//
// 做法：Tarjan 求割点。dfn/low + 边编号回边判定（可正确处理重边/自环）。
//       时间 O(N+M)，空间 O(N+M)。N < 100，多组数据，读到 N = 0 结束。
//
// 输入格式：每组第一行 N；随后至多 N 行，每行第一个数字是地点编号，
//           后面是该地点直接相连的地点编号；每组以单独一行 0 结束。
#include <cstdio>
#include <cstring>
#include <cstdlib>

static const int MAXN = 128;     // 题面 N < 100
static const int MAXA = 200005;  // 弧数上限：每组边数 <= N*N，双向存

static int head[MAXN], nxt[MAXA], to[MAXA], ecnt;
static int dfn[MAXN], low[MAXN], timer;
static unsigned char isCut[MAXN];
static int n;

static void addEdge(int u, int v) {
    if (ecnt + 2 > MAXA) return;  // 防御：不会触发
    to[ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt++;
}

// pe = 进入 u 的弧编号；反向弧编号为 pe ^ 1（建边时成对加入）
static void dfs(int u, int pe) {
    dfn[u] = low[u] = ++timer;
    int ch = 0;
    for (int e = head[u]; e != -1; e = nxt[e]) {
        if (e == pe) continue;
        int v = to[e];
        if (!dfn[v]) {
            ++ch;
            dfs(v, e ^ 1);
            if (low[v] < low[u]) low[u] = low[v];
            if (low[v] >= dfn[u]) isCut[u] = 1;
        } else if (dfn[v] < low[u]) {
            low[u] = dfn[v];  // 重边（非父边）也能把 low 拉回 dfn[父]，故重边安全
        }
    }
    if (pe == -1) isCut[u] = (ch > 1) ? 1 : 0;  // 根：子树数 > 1 才是割点
}

static char gline[1 << 18];

static int parseInts(const char *s, int *out, int cap) {
    int k = 0;
    const char *p = s;
    while (*p) {
        while (*p && !(*p >= '0' && *p <= '9') && *p != '-') ++p;
        if (!*p) break;
        char *end = 0;
        long val = strtol(p, &end, 10);  // strtol 接受 const char* 起点
        if (end == p) { ++p; continue; }
        if (k < cap) out[k++] = (int)val;
        p = end;
    }
    return k;
}

static int pendTok[8192];
static int pendCnt = 0;

// 取下一非空行的全部整数；EOF 返回 -1。用于保留「N 行后还写了邻接」的怪输入。
static int nextIntLine(int *out, int cap) {
    if (pendCnt > 0) {
        int m = pendCnt;
        pendCnt = 0;
        if (m > cap) m = cap;
        for (int i = 0; i < m; ++i) out[i] = pendTok[i];
        return m;
    }
    int k;
    do {
        if (fgets(gline, (int)sizeof(gline), stdin) == 0) return -1;
        k = parseInts(gline, out, cap);
    } while (k == 0);
    return k;
}

int main() {
    static int tok[8192];
    while (true) {
        int k = nextIntLine(tok, 8192);
        if (k < 0) break;
        int nn = tok[0];
        if (nn == 0) break;              // 最终块 N = 0
        if (nn < 0) break;
        if (nn > MAXN - 1) nn = MAXN - 1;
        n = nn;

        if (k > 1) {                     // N 与邻接写在同一行（防御性）
            pendCnt = k - 1;
            for (int i = 1; i < k; ++i) pendTok[i - 1] = tok[i];
        }

        ecnt = 0;
        for (int i = 0; i <= n; ++i) head[i] = -1;

        while (true) {
            int m = nextIntLine(tok, 8192);
            if (m < 0) break;            // 输入意外截断：按已有数据处理
            if (tok[0] == 0) break;      // 本组结束
            int u = tok[0];
            if (u < 1 || u > n) continue;
            for (int i = 1; i < m; ++i) {
                int v = tok[i];
                if (v >= 1 && v <= n && v != u) {
                    addEdge(u, v);
                    addEdge(v, u);       // 无向；重复给出也只形成重边，不影响割点
                }
            }
        }

        timer = 0;
        memset(dfn, 0, sizeof(dfn));
        memset(low, 0, sizeof(low));
        memset(isCut, 0, sizeof(isCut));
        for (int i = 1; i <= n; ++i)
            if (!dfn[i]) dfs(i, -1);

        int ans = 0;
        for (int i = 1; i <= n; ++i)
            if (isCut[i]) ++ans;
        printf("%d\n", ans);
    }
    return 0;
}
