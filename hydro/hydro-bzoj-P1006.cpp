#include <bits/stdc++.h>
using namespace std;
/* bzoj-P1006 [HNOI2008] 神奇的国度
 * 题意：n 个人 m 对认识关系；禁止诱导环 k>=4（题面「禁止四边关系、五边关系等等」）=> 弦图。
 *       任意一对相互认识的人不得同队 => 合法分队 = 图的正常染色，求最少颜色数。
 * 结论：弦图是完美图，最小染色数 = 最大团大小 ω。
 * 求 ω：MCS（最大势算法）给完美消除序，选点时的势 weight(v) 即「已选邻居数」，
 *       且这些已选邻居必构成团 => ω = max(weight(v)+1)。
 * 复杂度 O(n+m)（邻接先去重），n<=1e4, m<=1e6。
 */
static const int BUFSZ = 1 << 22;
static char ibuf[BUFSZ];
static size_t ilen = 0, ipos = 0;
static inline int gc() {
    if (ipos >= ilen) { ilen = fread(ibuf, 1, BUFSZ, stdin); ipos = 0; if (!ilen) return -1; }
    return (unsigned char)ibuf[ipos++];
}
static inline bool readInt(int &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sg = 1;
    if (c == '-') { sg = -1; c = gc(); }
    int s = 0;
    while (c >= '0' && c <= '9') { s = s * 10 + (c - '0'); c = gc(); }
    out = s * sg;
    return true;
}

int main() {
    int n, m;
    if (!readInt(n)) return 0;
    readInt(m);
    if (n <= 1) { printf("%d\n", n); return 0; }   /* n==1: 1 支队；n==0 不存在 */
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        if (!readInt(u)) break;
        readInt(v);
        if (u < 1 || u > n || v < 1 || v > n || u == v) continue; /* 防御：越界/自环 */
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    /* 去重：重复边会让势被多算一次（题面未保证简单图，去重只会更好） */
    for (int i = 1; i <= n; i++) {
        vector<int> &a = adj[i];
        if (a.size() > 1) {
            sort(a.begin(), a.end());
            a.erase(unique(a.begin(), a.end()), a.end());
        }
    }
    /* MCS：桶 + 双向链表，O(n+m) */
    vector<int> wt(n + 1, 0), nxt(n + 1, 0), prv(n + 1, 0), bhead(n + 1, -1);
    vector<char> vis(n + 1, 0);
    auto push = [&](int v, int w) {
        prv[v] = -1; nxt[v] = bhead[w];
        if (bhead[w] != -1) prv[bhead[w]] = v;
        bhead[w] = v;
    };
    auto pop = [&](int v, int w) {
        if (prv[v] != -1) nxt[prv[v]] = nxt[v]; else bhead[w] = nxt[v];
        if (nxt[v] != -1) prv[nxt[v]] = prv[v];
    };
    for (int i = 1; i <= n; i++) { wt[i] = 0; push(i, 0); }
    int maxw = 0, ans = 1;
    for (int it = 0; it < n; it++) {
        while (maxw > 0 && bhead[maxw] == -1) maxw--;
        int v = bhead[maxw];
        if (v < 0) break;              /* 防御：不变量下不可达，实测从未触发 */
        pop(v, maxw);
        vis[v] = 1;
        if (maxw + 1 > ans) ans = maxw + 1;
        const vector<int> &a = adj[v];
        for (size_t k = 0; k < a.size(); k++) {
            int u = a[k];
            if (vis[u]) continue;
            int w = wt[u];
            pop(u, w);
            wt[u] = w + 1;
            push(u, w + 1);
            if (w + 1 > maxw) maxw = w + 1;
        }
    }
    printf("%d\n", ans);
    return 0;
}
