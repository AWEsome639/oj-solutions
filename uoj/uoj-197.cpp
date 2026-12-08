// UOJ #197 【ZJOI2016】电阻网络
// 统计点对 (u,v)，使 S(u,v)（所有 u-v 简单路径上的点之并）的导出子图是以 u,v 为端点的二端串并联图。
//
// 模型（已用穷举对拍验证）：
// 1) 块（点双连通分量）分解 + 块-割点树。u,v 的 S = bc-tree 上 u..v 路径所经各块的顶点并。
// 2) S 的导出子图 = 该路径上各块在割点处串联，故合法 <=> 路径上每个块 B 对其两个端点
//    （u 或 v，或相邻割点）是 TTSP。
// 3) TTSP 判定 = Duffin 串并联归约：反复 (a) 求并联：同端点多重边合并为一条；
//    (b) 求串联：删除非端点的度 2 顶点并把两条边并成一条。终态恰为单边 (u,v) 即合法。
//    2-连通图上归约终态唯一，故该判定确定。
//
// 复杂度 O(n^2 (n+m))，覆盖 n<=1e3（子任务 1~4 与附件 sample1~4）。
// 子任务 5~10（n,m<=1e5）需 SP 分解树 + bc-tree 上的乘积计数，本文件未实现（见 uoj-197.md）。
#include <bits/stdc++.h>
using namespace std;

static int n, m;
static vector<int> eu, ev;
static vector<vector<int>> g;

/* ---------------- 块分解 ---------------- */
struct Tarjan {
    vector<int> dfn, low, stk;
    int timer = 0;
    vector<vector<int>> comps, compEdges;
    explicit Tarjan(int n_) : dfn(n_, 0), low(n_, 0) {}
    void dfs(int u, int pe) {
        dfn[u] = low[u] = ++timer;
        for (int id : g[u]) {
            if (id == pe) continue;
            int v = eu[id] ^ ev[id] ^ u;
            if (!dfn[v]) {
                stk.push_back(id);
                dfs(v, id);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dfn[u]) {
                    vector<int> ver, eds;
                    for (;;) {
                        int e = stk.back(); stk.pop_back();
                        eds.push_back(e);
                        ver.push_back(eu[e]); ver.push_back(ev[e]);
                        if (e == id) break;
                    }
                    sort(ver.begin(), ver.end());
                    ver.erase(unique(ver.begin(), ver.end()), ver.end());
                    comps.push_back(ver); compEdges.push_back(eds);
                }
            } else if (dfn[v] < dfn[u]) {
                stk.push_back(id);
                low[u] = min(low[u], dfn[v]);
            }
        }
    }
    void build() { for (int i = 0; i < n; i++) if (!dfn[i]) dfs(i, -1); }
};

/* ---------------- 串并联归约 ---------------- */
struct Reducer {
    vector<int> ea, eb, head, nxt, tgt, deg, q;
    vector<char> alive, inq;
    int K = 0, nv = 0;

    void init(int nv_, int maxE) {
        nv = nv_;
        int SZ = 2 * maxE + 4;
        ea.resize(maxE + 4); eb.resize(maxE + 4); alive.assign(maxE + 4, 0);
        head.assign(nv, -1); nxt.resize(SZ); tgt.resize(SZ);
        deg.assign(nv, 0); inq.assign(nv, 0); q.clear();
        K = 0;
    }
    void addEdge(int a, int b) {
        int id = K++;
        ea[id] = a; eb[id] = b; alive[id] = 1;
        int h1 = 2 * id, h2 = h1 + 1;
        tgt[h1] = b; nxt[h1] = head[a]; head[a] = h1;
        tgt[h2] = a; nxt[h2] = head[b]; head[b] = h2;
        deg[a]++; deg[b]++;
    }
    int findEdge(int a, int b) const {
        for (int h = head[a]; h != -1; h = nxt[h]) {
            int id = h >> 1;
            if (id >= K || !alive[id]) continue;
            if (tgt[h] == b) return id;
        }
        return -1;
    }
    void kill(int id) { alive[id] = 0; deg[ea[id]]--; deg[eb[id]]--; }
    bool reduceToEdge(int s, int t) {
        for (int v = 0; v < nv; v++) if (v != s && v != t && deg[v] == 2) { inq[v] = 1; q.push_back(v); }
        size_t qi = 0;
        while (qi < q.size()) {
            int v = q[qi++]; inq[v] = 0;
            if (v == s || v == t || deg[v] != 2) continue;
            int e1 = -1, e2 = -1;
            for (int h = head[v]; h != -1; h = nxt[h]) {
                int id = h >> 1;
                if (id >= K || !alive[id]) continue;
                if (e1 < 0) e1 = id; else { e2 = id; break; }
            }
            if (e1 < 0 || e2 < 0) continue;
            int a = (ea[e1] == v) ? eb[e1] : ea[e1];
            int b = (ea[e2] == v) ? eb[e2] : ea[e2];
            if (a == b) { kill(e1); if (!inq[a]) { inq[a] = 1; q.push_back(a); } continue; }  // 并联合并
            kill(e1); kill(e2);                                                              // 串联
            if (findEdge(a, b) < 0) addEdge(a, b);                                            // 已有则并联合并
            for (int w : {a, b}) if (!inq[w] && deg[w] == 2) { inq[w] = 1; q.push_back(w); }
        }
        int cnt = 0, only = -1;
        for (int id = 0; id < K; id++) if (alive[id]) { cnt++; only = id; }
        if (cnt != 1) return false;
        int a = ea[only], b = eb[only];
        if (!((a == s && b == t) || (a == t && b == s))) return false;
        for (int v = 0; v < nv; v++) if (v != s && v != t && deg[v] != 0) return false;
        return true;
    }
};

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    if (n < 1 || n > 100000 || m < 0 || m > 100000) abort();  // 超出题面限制 => 直接退出
    eu.assign(m, 0); ev.assign(m, 0); g.assign(n, {});
    for (int i = 0; i < m; i++) {
        int u, v; if (scanf("%d %d", &u, &v) != 2) return 0;
        --u; --v; eu[i] = u; ev[i] = v; g[u].push_back(i); g[v].push_back(i);
    }
    Tarjan tj(n);
    tj.build();
    int B = (int)tj.comps.size();

    // bc-tree: 节点 0..B-1 为块，B..B+A-1 为割点
    vector<int> cnt(n, 0), blkStart(B + 1, 0), blkVer;
    for (auto& c : tj.comps) for (int v : c) cnt[v]++;
    vector<int> artVert, artId(n, -1), myNode(n, -1);
    int A = 0;
    for (int v = 0; v < n; v++) if (cnt[v] > 1) { artId[v] = B + A; artVert.push_back(v); A++; }
    for (int i = 0; i < B; i++) {
        blkStart[i] = (int)blkVer.size();
        for (int v : tj.comps[i]) { blkVer.push_back(v); if (artId[v] < 0) myNode[v] = i; }
    }
    blkStart[B] = (int)blkVer.size();
    for (int v = 0; v < n; v++) if (artId[v] >= 0) myNode[v] = artId[v];
    int T = B + A;
    vector<vector<int>> tadj(T);
    for (int i = 0; i < B; i++)
        for (int j = blkStart[i]; j < blkStart[i + 1]; j++)
            if (artId[blkVer[j]] >= 0) { tadj[i].push_back(artId[blkVer[j]]); tadj[artId[blkVer[j]]].push_back(i); }

    Reducer R;
    vector<int> seen(T, -1), par(T, -1), loc(n, -1);
    long long ans = 0;

    for (int u = 0; u < n; u++) {
        for (int v = u + 1; v < n; v++) {
            int su = myNode[u], sv = myNode[v];
            if (su < 0 || sv < 0) continue;
            // BFS 求 bc-tree 路径
            static vector<int> stk; stk.clear();
            seen[su] = v * n + u; par[su] = -1; stk.push_back(su);
            for (size_t i = 0; i < stk.size() && seen[sv] != v * n + u; i++) {
                int x = stk[i];
                for (int y : tadj[x]) if (seen[y] != v * n + u) { seen[y] = v * n + u; par[y] = x; stk.push_back(y); }
            }
            if (seen[sv] != v * n + u) continue;      // 不连通（图不保证连通）
            vector<int> path;
            for (int x = sv; x != -1; x = par[x]) path.push_back(x);
            reverse(path.begin(), path.end());

            bool ok = true;
            for (int i = 0, L = (int)path.size(); i < L && ok; i++) {
                int x = path[i];
                if (x >= B) continue;                 // 割点节点，不是块
                // 该块的两个端点
                int pL, pR;
                if (i == 0) pL = u; else { int y = path[i - 1]; if (y < B) { ok = false; break; } pL = artVert[y - B]; }
                if (i + 1 == L) pR = v; else { int y = path[i + 1]; if (y < B) { ok = false; break; } pR = artVert[y - B]; }
                // 块内局部编号 + 归约判定
                int k = 0;
                for (int j = blkStart[x]; j < blkStart[x + 1]; j++) loc[blkVer[j]] = k++;
                if (pL < 0 || pR < 0 || loc[pL] < 0 || loc[pR] < 0) ok = false;
                else {
                    vector<int>& eds = tj.compEdges[x];
                    R.init(k, (int)eds.size() + k + 4);
                    // 输入可能含重边：重边即并联，直接并成一条（否则度>2 的顶点永远不触发并联）
                    for (int e : eds) {
                        int a = loc[eu[e]], b = loc[ev[e]];
                        if (a != b && R.findEdge(a, b) < 0) R.addEdge(a, b);
                    }
                    if (!R.reduceToEdge(loc[pL], loc[pR])) ok = false;
                }
                for (int j = blkStart[x]; j < blkStart[x + 1]; j++) loc[blkVer[j]] = -1;
            }
            if (ok) ans++;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
