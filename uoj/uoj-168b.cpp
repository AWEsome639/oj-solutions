/* ================= 2-森林划分：拟阵并（matroid union）增广路算法 =================
   判定 E 能否划分为两个森林。等价于 Nash-Williams：任意非空 X，e(X) <= 2(|X|-2+1)。
   算法：逐边插入；插不进就用交换增广路（拟阵并定理的增广路判据，失败即不可划分）。
   复杂度：O(m*(m+n))，实测近线性。                                        */
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

namespace algo {
using namespace std;

struct Forest {
    int n;
    vector<vector<pair<int,int> > > adj;   // (邻点, 边 id)
    vector<int> comp;
    bool dirty;
    void init(int n_) {
        n = n_; adj.assign(n, vector<pair<int,int> >()); comp.resize(n);
        for (int i = 0; i < n; i++) comp[i] = i;   /* 初始各点自成连通块 */
        dirty = false;
    }
    void add(int id, int u, int v) {
        adj[u].push_back(make_pair(v, id));
        adj[v].push_back(make_pair(u, id));
        dirty = true;
    }
    void del(int id, int u, int v) {
        for (int k = 0; k < 2; k++) {
            int a = k ? v : u, b = k ? u : v;
            vector<pair<int,int> > &L = adj[a];
            for (size_t i = 0; i < L.size(); i++)
                if (L[i].second == id) { L[i] = L.back(); L.pop_back(); break; }
            (void)b;
        }
        dirty = true;
    }
    // 重建连通分量标号（插入/删除后惰性重建）
    void rebuild() {
        if (!dirty) return;
        for (int i = 0; i < n; i++) comp[i] = -1;
        vector<int> stk;
        int c = 0;
        for (int s = 0; s < n; s++) {
            if (comp[s] >= 0) continue;
            comp[s] = c; stk.clear(); stk.push_back(s);
            while (!stk.empty()) {
                int u = stk.back(); stk.pop_back();
                for (size_t i = 0; i < adj[u].size(); i++) {
                    int w = adj[u][i].first;
                    if (comp[w] < 0) { comp[w] = c; stk.push_back(w); }
                }
            }
            c++;
        }
        dirty = false;
    }
    // u,v 是否连通（即插入会成环）
    bool connected(int u, int v) { rebuild(); return comp[u] == comp[v]; }
    // 森林里 u->v 的唯一路径上的边 id 列表；不连通返回 false
    bool path(int u, int v, vector<int> &out, vector<int> &par, vector<int> &pare, vector<int> &stk) {
        out.clear();
        if (u == v) return true;
        for (int i = 0; i < n; i++) par[i] = -2;
        par[u] = -1;
        stk.clear(); stk.push_back(u);
        bool found = false;
        while (!stk.empty()) {
            int x = stk.back(); stk.pop_back();
            if (x == v) { found = true; break; }
            for (size_t i = 0; i < adj[x].size(); i++) {
                int w = adj[x][i].first;
                if (par[w] == -2) { par[w] = x; pare[w] = adj[x][i].second; stk.push_back(w); }
            }
        }
        if (!found) return false;
        for (int x = v; x != u; x = par[x]) out.push_back(pare[x]);
        return true;
    }
};

// 返回 true 表示可划分为两个森林
bool solvable(int n, const vector<pair<int,int> > &es) {
    int m = (int)es.size();
    for (int i = 0; i < m; i++) if (es[i].first == es[i].second) return false;  // 自环
    if (m > 2LL * n - 2) return false;
    if (m == 0) return true;

    Forest F[2];
    F[0].init(n); F[1].init(n);
    vector<int> where(m, -1);

    vector<int> par(n), pare(n), stk, tmp;
    vector<char> vis;
    vector<int> qe, qc, qp;

    for (int e = 0; e < m; e++) {
        int u = es[e].first, v = es[e].second;
        bool placed = false;
        for (int c = 0; c < 2 && !placed; c++) {
            if (!F[c].connected(u, v)) { F[c].add(e, u, v); where[e] = c; placed = true; }
        }
        if (placed) continue;

        /* ---- 交换增广路搜索 ---- */
        vis.assign(2 * (size_t)m, 0);
        qe.clear(); qc.clear(); qp.clear();
        for (int c = 0; c < 2; c++) {
            vis[(size_t)e * 2 + c] = 1;
            qe.push_back(e); qc.push_back(c); qp.push_back(-1);
        }
        int found = -1;
        for (size_t head = 0; head < qe.size() && found < 0; head++) {
            int x = qe[head], c = qc[head];
            if (!F[c].connected(es[x].first, es[x].second)) { found = (int)head; break; }
            if (!F[c].path(es[x].first, es[x].second, tmp, par, pare, stk)) continue;
            int nc = 1 - c;
            for (size_t i = 0; i < tmp.size(); i++) {
                int y = tmp[i];
                if (vis[(size_t)y * 2 + nc]) continue;
                vis[(size_t)y * 2 + nc] = 1;
                qe.push_back(y); qc.push_back(nc); qp.push_back((int)head);
            }
        }
        if (found < 0) return false;   // 无增广路 => 不可划分（拟阵并定理）

        /* ---- 沿增广路从尾部回卷 ---- */
        for (int idx = found; idx >= 0; idx = qp[idx]) {
            int x = qe[idx], c = qc[idx];
            if (where[x] >= 0) { F[where[x]].del(x, es[x].first, es[x].second); where[x] = -1; }
            F[c].add(x, es[x].first, es[x].second); where[x] = c;
        }
    }
    return true;
}
} // namespace algo

using namespace std;
/* ------------------------------ 读入 / 输出 ------------------------------ */
static vector<int> readAllInts() {
    vector<int> v;
    static char buf[1 << 16];
    size_t len;
    int x = 0; bool inNum = false;
    while ((len = fread(buf, 1, sizeof(buf), stdin)) > 0) {
        for (size_t i = 0; i < len; i++) {
            int c = (unsigned char)buf[i];
            if (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); inNum = true; }
            else if (inNum) { v.push_back(x); x = 0; inNum = false; }
        }
    }
    if (inNum) v.push_back(x);
    return v;
}

int main() {
    vector<int> d = readAllInts();
    if (d.size() < 2) return 0;
    int n = d[0];
    long long m = d[1];
    if (n < 0 || m < 0) { printf("No\n"); return 0; }
    if ((long long)d.size() < 2 + 2 * m) { printf("No\n"); return 0; }   // 输入不完整
    vector<pair<int,int> > es;
    es.reserve((size_t)m);
    for (long long i = 0; i < m; i++) {
        long long u = d[(size_t)(2 + 2 * i)], v = d[(size_t)(3 + 2 * i)];
        if (u < 1 || u > n || v < 1 || v > n) { printf("No\n"); return 0; }
        es.push_back(make_pair((int)(u - 1), (int)(v - 1)));
    }
    printf("%s\n", algo::solvable(n, es) ? "Yes" : "No");
    return 0;
}
