#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 400005;
int par[MAXN], sz[MAXN];
vector<int> memb[MAXN];
bool one[MAXN];
int connTime[MAXN];

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
inline int gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, 1 << 20, stdin); ipos = 0; if (ilen <= 0) return -1; }
    return ibuf[ipos++];
}
inline int readInt() {
    int c = gc();
    while (c <= ' ' && c != -1) c = gc();
    int x = 0;
    while (c > ' ') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
inline void readWord(char *s) {
    int c = gc();
    while (c <= ' ' && c != -1) c = gc();
    int p = 0;
    while (c > ' ') { s[p++] = (char)c; c = gc(); }
    s[p] = 0;
}

int findRoot(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

int main() {
    int n = readInt(), m = readInt(), q = readInt();
    vector<int> eu(m + 1), ev(m + 1);
    for (int i = 1; i <= m; ++i) { eu[i] = readInt(); ev[i] = readInt(); }
    vector<int> del(m + 1, q + 1);
    vector<int> isDelete(q + 1, 0), delEdge(q + 1, 0);
    vector<int> gcs;
    char op[16];
    for (int t = 1; t <= q; ++t) {
        readWord(op);
        if (op[0] == 'G') {
            gcs.push_back(t);
        } else {
            int x = readInt();
            isDelete[t] = 1;
            delEdge[t] = x;
            del[x] = t;
        }
    }
    vector<unsigned long long> a(n + 1);
    for (int i = 1; i <= n; ++i) a[i] = (unsigned long long)readInt();
    for (int i = 1; i <= n; ++i) {
        par[i] = i; sz[i] = 1; memb[i].clear(); memb[i].push_back(i);
        one[i] = false; connTime[i] = 0;
    }
    // Add edges that are never deleted: these are present at the end.
    for (int e = 1; e <= m; ++e) {
        if (del[e] != q + 1) continue;
        int u = findRoot(eu[e]), v = findRoot(ev[e]);
        if (u == v) continue;
        if (sz[u] < sz[v]) swap(u, v);
        par[v] = u; sz[u] += sz[v];
        if (memb[u].size() < memb[v].size()) memb[u].swap(memb[v]);
        memb[u].insert(memb[u].end(), memb[v].begin(), memb[v].end());
        memb[v].clear();
    }
    int r1 = findRoot(1);
    one[r1] = true;
    for (int x : memb[r1]) connTime[x] = q + 1;
    // Add deleted edges back in reverse time order.
    for (int t = q; t >= 1; --t) {
        if (!isDelete[t]) continue;
        int e = delEdge[t];
        int u = findRoot(eu[e]), v = findRoot(ev[e]);
        if (u == v) continue;
        if (sz[u] < sz[v]) swap(u, v);
        bool ou = one[u], ov = one[v];
        if (ou && !ov) {
            for (int x : memb[v]) connTime[x] = t - 1;
        } else if (!ou && ov) {
            for (int x : memb[u]) connTime[x] = t - 1;
        }
        par[v] = u; sz[u] += sz[v];
        one[u] = ou || ov;
        if (memb[u].size() < memb[v].size()) memb[u].swap(memb[v]);
        memb[u].insert(memb[u].end(), memb[v].begin(), memb[v].end());
        memb[v].clear();
    }
    unsigned long long ans = 0;
    for (int i = 1; i <= n; ++i) {
        int kill;
        vector<int>::iterator it = upper_bound(gcs.begin(), gcs.end(), connTime[i]);
        if (it == gcs.end()) kill = q + 1;
        else kill = *it;
        ans += a[i] * (unsigned long long)kill;
    }
    printf("%llu\n", ans);
    return 0;
}
