// UOJ #510 【JOISC2020】首都 (Capital)
// 题意：树 N 点，每点颜色 C_i (1..K)，选一个颜色集合 S 使并集连通，最小化 |S|-1。
// 结论：answer = min over 颜色 c of |closure(c)| - 1，closure = 从该颜色出发不断把
//       已被覆盖路径上的颜色全部并入，直到闭合（闭包）。
// 做法：点分治。对每级分治中心 u 以 C[u] 为种子在"当前连通块 R"内贪心扩张；
//       若队列中某颜色在 R 内的点数 < 全局点数，说明闭包要越过 R 的边界（必经过
//       某个上层分治中心），本层放弃——真最小闭包的"最深包含它的 R 的中心"必在
//       该闭包内，故最优值不会漏。复杂度 O(N log N)。
#include <cstdio>
#include <vector>

static const int MAXN = 200005;

int n, K;
int ehead[MAXN], enxt[2 * MAXN], eto[2 * MAXN], ecnt;

int C[MAXN];
int totCol[MAXN];              // 全局每种颜色的点数
int cstart[MAXN], clist[MAXN]; // CSR: 每种颜色的点表
int cpos[MAXN];                // 临时

int del[MAXN], sz[MAXN], par[MAXN];
int cntCol[MAXN];              // 当前连通块内每种颜色的点数
int visNode[MAXN], visCol[MAXN];
int markTok = 0;

static inline int readInt() {
    int c = getchar();
    while (c != '-' && (c < '0' || c > '9')) {
        if (c == EOF) return 0;
        c = getchar();
    }
    int sgn = 1;
    if (c == '-') { sgn = -1; c = getchar(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getchar(); }
    return x * sgn;
}

static inline void addEdge(int u, int v) {
    eto[++ecnt] = v; enxt[ecnt] = ehead[u]; ehead[u] = ecnt;
}

int main() {
    n = readInt(); K = readInt();
    for (int i = 1; i < n; ++i) {
        int a = readInt(), b = readInt();
        addEdge(a, b); addEdge(b, a);
    }
    for (int i = 1; i <= n; ++i) C[i] = readInt();

    for (int i = 1; i <= n; ++i) ++totCol[C[i]];
    cstart[1] = 0;
    for (int c = 2; c <= K; ++c) cstart[c] = cstart[c - 1] + totCol[c - 1];
    for (int c = 1; c <= K; ++c) cpos[c] = cstart[c];
    for (int i = 1; i <= n; ++i) { int c = C[i]; clist[cpos[c]++] = i; }

    std::vector<int> starts, comp, que;
    starts.reserve(n); comp.reserve(n); que.reserve(K + 1);

    int ans = K;                 // 上界：全合并
    starts.push_back(1);

    while (!starts.empty()) {
        int s = starts.back(); starts.pop_back();
        if (del[s]) continue;

        // ---- 1. 收集当前连通块（以 s 为根），算 size，找重心 ----
        comp.clear();
        comp.push_back(s); par[s] = 0;
        for (int qi = 0; qi < (int)comp.size(); ++qi) {
            int u = comp[qi];
            for (int e = ehead[u]; e; e = enxt[e]) {
                int v = eto[e];
                if (v == par[u] || del[v]) continue;
                par[v] = u; comp.push_back(v);
            }
        }
        int m = (int)comp.size();
        for (int i = 0; i < m; ++i) sz[comp[i]] = 1;
        for (int i = m - 1; i >= 1; --i) { int u = comp[i]; sz[par[u]] += sz[u]; }

        int cen = comp[0], best = m + 1;
        for (int i = 0; i < m; ++i) {
            int u = comp[i];
            int mx = m - sz[u];
            for (int e = ehead[u]; e; e = enxt[e]) {
                int v = eto[e];
                if (del[v] || v == par[u]) continue;
                if (sz[v] > mx) mx = sz[v];
            }
            if (mx < best) { best = mx; cen = u; }
        }

        // ---- 2. 以重心为根重挂 par，并统计块内颜色计数 ----
        comp.clear();
        comp.push_back(cen); par[cen] = 0;
        for (int qi = 0; qi < (int)comp.size(); ++qi) {
            int u = comp[qi];
            ++cntCol[C[u]];
            for (int e = ehead[u]; e; e = enxt[e]) {
                int v = eto[e];
                if (v == par[u] || del[v]) continue;
                par[v] = u; comp.push_back(v);
            }
        }

        // ---- 3. 在块内贪心求闭包 ----
        ++markTok;
        que.clear();
        bool ok = true;
        int seed = C[cen];
        if (cntCol[seed] != totCol[seed]) ok = false;
        else { visCol[seed] = markTok; que.push_back(seed); }

        for (int qi = 0; ok && qi < (int)que.size(); ++qi) {
            int d = que[qi];
            if (cntCol[d] != totCol[d]) { ok = false; break; }   // 该颜色有点在块外
            int st = cstart[d], en = st + totCol[d];
            for (int k = st; k < en; ++k) {
                int v = clist[k];
                while (visNode[v] != markTok) {
                    visNode[v] = markTok;
                    int cd = C[v];
                    if (visCol[cd] != markTok) { visCol[cd] = markTok; que.push_back(cd); }
                    v = par[v];
                    if (v == 0) break;
                }
            }
        }
        if (ok && (int)que.size() < ans) ans = (int)que.size();

        // ---- 4. 清计数、删重心、压入子块 ----
        for (int i = 0; i < (int)comp.size(); ++i) cntCol[C[comp[i]]] = 0;
        del[cen] = 1;
        for (int e = ehead[cen]; e; e = enxt[e]) {
            int v = eto[e];
            if (!del[v]) starts.push_back(v);
        }
    }

    printf("%d\n", ans - 1);
    return 0;
}
