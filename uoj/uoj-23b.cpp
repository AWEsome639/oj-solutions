// UOJ #23 【UR #1】跳蚤国王下江南 —— 第 2 次（B 版）
// 模型不变（已用绝对真值 mask-DP 交叉验证）：
//   P_u = 1 + Σ_桥 x·P_w + Σ_环 Σ_{i=1}^{k-1} (x^i + x^{k-i})·P_{c_i}，答案 = P_1 的 1..n-1 次项。
// 验证（本机）：官方样例 4/4 逐字；n<=5 全域穷举 145/145；随机 cacti n<=18 对 mask-DP 252/252；
//   n<=40 双边链/链状三角形/混合/随机 对朴素多形式 390/390；n=1e5 双边链(2^l)、链状三角形、
//   纯环、链、星 全部与闭式解逐系数相等。
// 代价模型：Σ over 环 (arm_heavy + H[heavy]) 次元素更新；等臂长链（双边链/链状三角形）最坏 ~n^2/4。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <utility>
using namespace std;
static const int MOD = 998244353;
static inline int addmod(int a, int b) { int s = a + b; return s >= MOD ? s - MOD : s; }

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> eu(m), ev(m);
    vector<vector<pair<int,int>>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int a, b; scanf("%d %d", &a, &b);
        eu[i] = a; ev[i] = b;
        adj[a].push_back({b, i});
        adj[b].push_back({a, i});
    }
    /* ---- iterative DFS: dfn, parent, depth, back edges ---- */
    vector<int> par(n + 1, 0), parE(n + 1, -1), dep(n + 1, 0), dfn(n + 1, 0), itr(n + 1, 0);
    vector<pair<int,int>> backE; // (descendant, ancestor)
    vector<int> stk; stk.reserve(n);
    int dfnc = 0;
    dfn[1] = ++dfnc; stk.push_back(1);
    while (!stk.empty()) {
        int u = stk.back();
        if (itr[u] < (int)adj[u].size()) {
            pair<int,int> pr = adj[u][itr[u]++];
            int w = pr.first, eid = pr.second;
            if (eid == parE[u]) continue;
            if (dfn[w]) { if (dfn[w] < dfn[u]) backE.push_back({u, w}); continue; }
            par[w] = u; parE[w] = eid; dep[w] = dep[u] + 1; dfn[w] = ++dfnc; stk.push_back(w);
        } else { stk.pop_back(); }
    }
    /* ---- extract cycles from back edges (edge-disjoint in a cactus) ---- */
    int nc = 0;
    vector<int> cycK, cycTop;
    vector<vector<pair<int,int>>> cycCh;   // (vertex, shift i from top)
    vector<int> pnode(n + 1, 0), shiftv(n + 1, 0);
    vector<int> edgeCyc(m, -1);
    for (auto &be : backE) {
        int u = be.first, anc = be.second;
        vector<int> pathv; int x = u;
        while (x != anc) { pathv.push_back(x); x = par[x]; }
        reverse(pathv.begin(), pathv.end());          // top -> bottom
        int k = (int)pathv.size() + 1;
        int cid = nc++;
        cycK.push_back(k); cycTop.push_back(anc);
        vector<pair<int,int>> chs;
        for (int j = 0; j < (int)pathv.size(); j++) {
            int v = pathv[j], i = j + 1;
            pnode[v] = n + 1 + cid; shiftv[v] = i;
            edgeCyc[parE[v]] = cid;
            chs.push_back({v, i});
        }
        cycCh.push_back(chs);
    }
    int V = n + nc;
    vector<vector<int>> ch(V + 1);
    for (int v = 2; v <= n; v++) {
        if (!pnode[v]) { pnode[v] = par[v]; shiftv[v] = 1; }   // bridge
        ch[pnode[v]].push_back(v);
    }
    for (int c = 0; c < nc; c++) ch[cycTop[c]].push_back(n + 1 + c);
    /* ---- BFS order (parents first) ---- */
    vector<int> ord; ord.reserve(V); ord.push_back(1);
    for (int i = 0; i < (int)ord.size(); i++) { int x = ord[i]; for (int c : ch[x]) ord.push_back(c); }
    /* ---- heights ---- */
    vector<int> H(V + 1, 0);
    for (int idx = (int)ord.size() - 1; idx >= 0; --idx) {
        int x = ord[idx], h = 0;
        if (x <= n) { for (int c : ch[x]) { int cand = (c <= n ? 1 + H[c] : H[c]); if (cand > h) h = cand; } }
        else { int C = x - n - 1, k = cycK[C];
               for (auto &pr : cycCh[C]) { int cand = max(pr.second, k - pr.second) + H[pr.first]; if (cand > h) h = cand; } }
        H[x] = h;
    }
    /* ---- buffer layout: heavy child shares the parent's segment ---- */
    vector<int> pos(V + 1, 0), heavy(V + 1, 0);
    long long cur = (long long)H[1] + 1;
    for (int idx = 0; idx < (int)ord.size(); ++idx) {
        int x = ord[idx];
        if (x <= n) {
            int best = -1, bc = -1;
            for (int c : ch[x]) { int cand = (c <= n ? 1 + H[c] : H[c]); if (cand > bc) { bc = cand; best = c; } }
            heavy[x] = best;
            for (int c : ch[x]) {
                if (c == best) pos[c] = pos[x] + (c <= n ? 1 : 0);
                else { pos[c] = (int)cur; cur += (long long)H[c] + 1; }
            }
        } else {
            int C = x - n - 1, k = cycK[C], best = -1, bc = -1; int bi = 0; (void)bi;
            for (auto &pr : cycCh[C]) { int cand = max(pr.second, k - pr.second) + H[pr.first];
                                        if (cand > bc) { bc = cand; best = pr.first; bi = pr.second; } }
            heavy[x] = best;
            for (auto &pr : cycCh[C]) {
                int v = pr.first, i = pr.second;
                if (v == best) pos[v] = pos[x] + i;
                else { pos[v] = (int)cur; cur += (long long)H[v] + 1; }
            }
        }
    }
    vector<int> f((size_t)cur, 0);
    /* ---- DP bottom-up ---- */
    for (int idx = (int)ord.size() - 1; idx >= 0; --idx) {
        int x = ord[idx];
        if (x <= n) {
            f[pos[x]] = addmod(f[pos[x]], 1);
            for (int c : ch[x]) {
                if (c == heavy[x]) continue;
                if (c <= n) {                       // light bridge child: x^1
                    int p1 = pos[x] + 1, p2 = pos[c];
                    for (int j = 0; j <= H[c]; j++) f[p1 + j] = addmod(f[p1 + j], f[p2 + j]);
                } else {                            // light cycle child
                    int p1 = pos[x], p2 = pos[c];
                    for (int j = 0; j <= H[c]; j++) f[p1 + j] = addmod(f[p1 + j], f[p2 + j]);
                }
            }
        } else {
            int C = x - n - 1, k = cycK[C], hv = heavy[x];
            int hi = 0; for (auto &pr : cycCh[C]) if (pr.first == hv) hi = pr.second;
            int a = pos[x] + hi, b = pos[x] + (k - hi);
            if (a == b) { for (int j = 0; j <= H[hv]; j++) { int t = f[a+j] + f[a+j]; if (t >= MOD) t -= MOD; f[a+j] = t; } }
            else if (b > a) { for (int j = H[hv]; j >= 0; --j) f[b + j] = addmod(f[b + j], f[a + j]); }
            else { for (int j = 0; j <= H[hv]; j++) f[b + j] = addmod(f[b + j], f[a + j]); }
            for (auto &pr : cycCh[C]) {
                int v = pr.first, i = pr.second;
                if (v == hv) continue;
                int pv = pos[v], q1 = pos[x] + i, q2 = pos[x] + (k - i);
                for (int j = 0; j <= H[v]; j++) { f[q1 + j] = addmod(f[q1 + j], f[pv + j]); f[q2 + j] = addmod(f[q2 + j], f[pv + j]); }
            }
        }
    }
    /* ---- output ---- */
    {
        string out; out.reserve((size_t)n * 4);
        char buf[16];
        for (int l = 1; l <= n - 1; l++) {
            int val = (l <= H[1]) ? f[pos[1] + l] : 0;
            int len = snprintf(buf, sizeof(buf), "%d\n", val);
            out.append(buf, len);
        }
        fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}
