// LOJ 2065 「SDOI2016」模式字符串
// 点分治 + 双哈希
// 关键观察：路径 u->v 经过重心 c 时，路径串 = S^k  (k>=1)
//   记 du = dist(u,c), dv = dist(v,c)，总长 = du+dv+1，必须为 m 的倍数。
//   路径 u->c 是 S^\infty 的长度 du+1 的前缀；而 v->c 恰好是 (revS)^\infty 的长度 dv+1 的前缀。
//   于是每个点只需两个 bool：up（匹配 S^\infty 前缀）、dn（匹配 (revS)^\infty 前缀）。
//   按 dist mod m 分桶计数即可。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <algorithm>

typedef unsigned long long u64;

static const int MAXN = 1000005;

static char rbuf[1 << 16];
static int rlen = 0, rpos = 0;
static inline int gc() {
    if (rpos == rlen) {
        rlen = (int)fread(rbuf, 1, 1 << 16, stdin);
        rpos = 0;
        if (rlen <= 0) return -1;
    }
    return rbuf[rpos++];
}
static int readInt() {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    if (c == -1) return -1;
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static void readStr(char *s, int n) {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    int i = 0;
    while (i < n && c != -1 && c > ' ') { s[i++] = (char)c; c = gc(); }
    while (i < n) s[i++] = 0;
}

static char cols[MAXN];   // 结点字符，cols[i-1] 是结点 i
static char pat[MAXN];    // 模式串

static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN];
static int sz[MAXN], par[MAXN];
static char removed[MAXN];

static u64 pow1[MAXN], pow2[MAXN];
static u64 HS1[MAXN], HS2[MAXN], HR1[MAXN], HR2[MAXN];

static int cntA[MAXN], cntB[MAXN], verA[MAXN], verB[MAXN];

static int orderBuf[MAXN], stkA[MAXN];
static int compStack[2 * MAXN];

static int sNode[MAXN], sPar[MAXN], sDep[MAXN];
static u64 sH1[MAXN], sH2[MAXN];

static int bNode[MAXN], bDep[MAXN];
static char bUp[MAXN], bDn[MAXN];

int main() {
    const u64 B1 = 0x9E3779B97F4A7C15ULL | 1ULL;
    const u64 B2 = 0xC2B2AE3D27D4EB4FULL | 1ULL;

    int C = readInt();
    long long ans = 0;
    int curVer = 0;   // 版本戳必须跨测试单调递增，否则会与上一组测试的戳碰撞
    while (C-- > 0) {
        int n = readInt(), m = readInt();
        if (n <= 0) continue;
        readStr(cols, n);
        for (int i = 1; i <= n; i++) { head[i] = -1; removed[i] = 0; }
        int ecnt = 0;
        for (int i = 0; i < n - 1; i++) {
            int u = readInt(), v = readInt();
            to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
            to[ecnt] = u; nxt[ecnt] = head[v]; head[v] = ecnt++;
        }
        readStr(pat, m);
        if (m <= 0) { printf("0\n"); continue; }

        pow1[0] = 1; pow2[0] = 1;
        for (int i = 1; i <= n; i++) { pow1[i] = pow1[i - 1] * B1; pow2[i] = pow2[i - 1] * B2; }
        HS1[0] = HS2[0] = HR1[0] = HR2[0] = 0;
        for (int i = 0; i < n; i++) {
            int j = i % m;
            u64 a = (u64)(pat[j] - 'A' + 1);
            u64 b = (u64)(pat[m - 1 - j] - 'A' + 1);
            HS1[i + 1] = HS1[i] + a * pow1[i];
            HS2[i + 1] = HS2[i] + a * pow2[i];
            HR1[i + 1] = HR1[i] + b * pow1[i];
            HR2[i + 1] = HR2[i] + b * pow2[i];
        }

        ans = 0;
        int compTop = 0;
        compStack[compTop++] = 1;
        while (compTop > 0) {
            int start = compStack[--compTop];
            if (removed[start]) continue;
            // 收集连通块
            int ns = 0, cntNodes = 0;
            stkA[ns++] = start; par[start] = 0;
            while (ns > 0) {
                int u = stkA[--ns];
                orderBuf[cntNodes++] = u;
                for (int e = head[u]; e != -1; e = nxt[e]) {
                    int v = to[e];
                    if (v == par[u] || removed[v]) continue;
                    par[v] = u;
                    stkA[ns++] = v;
                }
            }
            for (int i = 0; i < cntNodes; i++) sz[orderBuf[i]] = 1;
            for (int i = cntNodes - 1; i > 0; i--) { int u = orderBuf[i]; sz[par[u]] += sz[u]; }
            int cent = orderBuf[0], best = cntNodes + 1;
            for (int i = 0; i < cntNodes; i++) {
                int u = orderBuf[i];
                int mx = cntNodes - sz[u];
                for (int e = head[u]; e != -1; e = nxt[e]) {
                    int v = to[e];
                    if (removed[v] || par[v] != u) continue;
                    if (sz[v] > mx) mx = sz[v];
                }
                if (mx < best) { best = mx; cent = u; }
            }
            // ---- 处理重心 cent ----
            ++curVer;
            int cc = cols[cent - 1] - 'A' + 1;
            if (cc == pat[0] - 'A' + 1) { verA[0] = curVer; cntA[0] = 1; }
            if (cc == pat[m - 1] - 'A' + 1) { verB[0] = curVer; cntB[0] = 1; }

            for (int e = head[cent]; e != -1; e = nxt[e]) {
                int v0 = to[e];
                if (removed[v0]) continue;
                int cnt = 0;
                int sptop = 0;
                int v0c = cols[v0 - 1] - 'A' + 1;
                sNode[sptop] = v0; sPar[sptop] = cent; sDep[sptop] = 1;
                sH1[sptop] = (u64)cc * B1 + (u64)v0c;
                sH2[sptop] = (u64)cc * B2 + (u64)v0c;
                sptop++;
                while (sptop > 0) {
                    --sptop;
                    int u = sNode[sptop], p = sPar[sptop], d = sDep[sptop];
                    u64 u1 = sH1[sptop], u2 = sH2[sptop];
                    bNode[cnt] = u; bDep[cnt] = d;
                    bUp[cnt] = (char)(u1 == HS1[d + 1] && u2 == HS2[d + 1]);
                    bDn[cnt] = (char)(u1 == HR1[d + 1] && u2 == HR2[d + 1]);
                    cnt++;
                    for (int ee = head[u]; ee != -1; ee = nxt[ee]) {
                        int w = to[ee];
                        if (w == p || removed[w]) continue;
                        int wv = cols[w - 1] - 'A' + 1;
                        sNode[sptop] = w; sPar[sptop] = u; sDep[sptop] = d + 1;
                        sH1[sptop] = u1 * B1 + (u64)wv;
                        sH2[sptop] = u2 * B2 + (u64)wv;
                        sptop++;
                    }
                }
                for (int i = 0; i < cnt; i++) {
                    int d = bDep[i];
                    int rm = m - 1 - d % m;
                    if (bUp[i] && verB[rm] == curVer) ans += cntB[rm];
                    if (bDn[i] && verA[rm] == curVer) ans += cntA[rm];
                }
                for (int i = 0; i < cnt; i++) {
                    int r = bDep[i] % m;
                    if (bUp[i]) {
                        if (verA[r] != curVer) { verA[r] = curVer; cntA[r] = 0; }
                        cntA[r]++;
                    }
                    if (bDn[i]) {
                        if (verB[r] != curVer) { verB[r] = curVer; cntB[r] = 0; }
                        cntB[r]++;
                    }
                }
            }
            removed[cent] = 1;
            for (int e = head[cent]; e != -1; e = nxt[e]) {
                int v = to[e];
                if (!removed[v]) compStack[compTop++] = v;
            }
        }
        printf("%lld\n", ans);
    }
    return 0;
}
