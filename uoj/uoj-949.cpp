// UOJ #949 【UER #12】电网检修
// 两个走者从 1 号点出发，任一步只有一人移动，任意时刻两点距离 <= k，需访问所有点，最小总步数。
//
// 结论（对拍验证：n<=7 全部 84 个不同构 rooted 树 × 全部 k 与 BFS 真值完全一致）：
//   设 h[v] = v 的子树高度（v 到子树内最远点的边数），
//   边 (p,v) 记作“强制边” 当且仅当 h[v] >= k：此时探到该子树最深处时同伴必须也在子树内，
//   故两端都必须进入该子树。
//   E = 强制边条数；w[u] = root->u 路径上的强制边条数；
//   M = max over u of ( min(k, c1[u]+c2[u]) + 2*w[u] )，c1,c2 为 u 的最长/次长“子臂长度”(h[child]+1)。
//   answer = 2*(n-1) + 2*E - M
#include <cstdio>
#include <cstdlib>
#include <vector>
#include <algorithm>

static const int MAXN = 1000000 + 5;

static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt = 0;
static int par[MAXN], ord[MAXN], hh[MAXN], c1[MAXN], c2[MAXN], ww[MAXN];

static inline void addEdge(int u, int v) {
    to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

int main() {
    // ---- fast input ----
    static char *buf = NULL;
    static size_t cap = 1 << 22, len = 0, pos = 0;
    if (buf == NULL) buf = (char *)malloc(cap);
    auto readInt = [&](long long &x) -> bool {
        // skip whitespace
        for (;;) {
            if (pos >= len) {
                len = fread(buf, 1, cap, stdin);
                pos = 0;
                if (len == 0) return false;
            }
            char c = buf[pos];
            if (c == ' ' || c == '\n' || c == '\r' || c == '\t') { pos++; continue; }
            break;
        }
        long long val = 0;
        for (;;) {
            if (pos >= len) {
                len = fread(buf, 1, cap, stdin);
                pos = 0;
                if (len == 0) break;
            }
            char c = buf[pos];
            if (c < '0' || c > '9') { pos++; break; }
            val = val * 10 + (c - '0');
            pos++;
        }
        x = val;
        return true;
    };

    long long n = 0, k = 0;
    if (!readInt(n)) return 0;
    readInt(k);
    int N = (int)n;
    for (int i = 0; i <= N; i++) head[i] = -1;
    ecnt = 0;
    for (int i = 0; i < N - 1; i++) {
        long long u, v;
        readInt(u); readInt(v);
        addEdge((int)u, (int)v);
        addEdge((int)v, (int)u);
    }

    // ---- BFS from vertex 1 (index 1..N) ----
    int qn = 0;
    for (int i = 1; i <= N; i++) par[i] = 0;
    ord[qn++] = 1; par[1] = -1;
    for (int qi = 0; qi < qn; qi++) {
        int u = ord[qi];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (par[v] == 0) { par[v] = u; ord[qn++] = v; }
        }
    }

    // ---- heights (reverse BFS order) + two longest child arms ----
    for (int i = 1; i <= N; i++) { hh[i] = 0; c1[i] = 0; c2[i] = 0; }
    long long E = 0;
    for (int qi = N - 1; qi >= 0; qi--) {
        int u = ord[qi];
        if (par[u] > 0) {
            int p = par[u];
            int arm = hh[u] + 1;              // length of arm p -> deepest in u's subtree
            if (arm > c1[p]) { c2[p] = c1[p]; c1[p] = arm; }
            else if (arm > c2[p]) { c2[p] = arm; }
            if (hh[u] >= k) E++;              // forced edge (p,u)
            if (hh[u] + 1 > hh[p]) hh[p] = hh[u] + 1;
        }
    }

    // ---- w[u]: number of forced edges on root->u path (BFS order) ----
    long long M = 0;
    ww[1] = 0;
    for (int qi = 0; qi < N; qi++) {
        int u = ord[qi];
        if (par[u] > 0) {
            int p = par[u];
            ww[u] = ww[p] + (hh[u] >= k ? 1 : 0);
        }
        long long best = c1[u] + c2[u];
        if (best > k) best = k;
        long long cand = best + 2LL * ww[u];
        if (cand > M) M = cand;
    }

    long long ans = 2LL * (N - 1) + 2LL * E - M;
    printf("%lld\n", ans);
    return 0;
}
