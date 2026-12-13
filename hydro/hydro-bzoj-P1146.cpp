#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 80005;
static const int MAXE = 2 * MAXN;
static const int LOG = 17;

int n, q, K;
int initv[MAXN];

int head[MAXN], nxt[MAXE], to[MAXE], ecnt;
void addedge(int u, int v) { to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++; }

int par[MAXN][LOG];
int dep[MAXN], tin[MAXN], toutv[MAXN], sz[MAXN], ordv[MAXN];

struct Ev {
    int kind;   /* 0 = modify, 1 = query(of k-th smallest) */
    int a, b, c, d, k, id;
};
vector<Ev> evs;
int ans[MAXN];
int valcur[MAXN];

int bit[MAXN + 2];

static inline void bitadd(int i, int v) { for (; i <= n + 1; i += i & (-i)) bit[i] += v; }
static inline int bitsum(int i) { int s = 0; for (; i > 0; i -= i & (-i)) s += bit[i]; return s; }
static inline void subtree_add(int u, int v) { bitadd(tin[u], v); bitadd(toutv[u] + 1, -v); }

int lca_node(int u, int v) {
    if (dep[u] < dep[v]) { int t = u; u = v; v = t; }
    int d = dep[u] - dep[v];
    for (int j = 0; d; j++, d >>= 1) if (d & 1) u = par[u][j];
    if (u == v) return u;
    for (int j = LOG - 1; j >= 0; j--)
        if (par[u][j] != par[v][j]) { u = par[u][j]; v = par[v][j]; }
    return par[u][0];
}

void solve(int l, int r, vector<int> &ids, int qcnt) {
    if (qcnt == 0 || ids.empty()) return;
    if (l == r) {
        for (size_t i = 0; i < ids.size(); i++) {
            Ev &e = evs[ids[i]];
            if (e.kind == 1) ans[e.id] = l;
        }
        return;
    }
    int mid = (l + r) >> 1;
    vector<int> L, R;
    L.reserve(ids.size()); R.reserve(ids.size());
    int qL = 0, qR = 0;
    for (size_t i = 0; i < ids.size(); i++) {
        int id = ids[i];
        Ev &e = evs[id];
        if (e.kind == 0) {
            if (e.b <= mid) { subtree_add(e.a, e.c); L.push_back(id); }
            else R.push_back(id);
        } else {
            int cnt = bitsum(e.a) + bitsum(e.b) - 2 * bitsum(e.c) + ((e.d >= l && e.d <= mid) ? 1 : 0);
            if (cnt >= e.k) { L.push_back(id); qL++; }
            else { e.k -= cnt; R.push_back(id); qR++; }
        }
    }
    for (size_t i = 0; i < L.size(); i++) {
        Ev &e = evs[L[i]];
        if (e.kind == 0) subtree_add(e.a, -e.c);
    }
    solve(l, mid, L, qL);
    solve(mid + 1, r, R, qR);
}

int main() {
    if (scanf("%d %d", &n, &q) != 2) return 0;
    for (int i = 1; i <= n; i++) scanf("%d", &initv[i]);
    memset(head, -1, sizeof(head));
    ecnt = 0;
    for (int i = 1; i < n; i++) {
        int x, y; scanf("%d %d", &x, &y);
        addedge(x, y); addedge(y, x);
    }

    /* iterative preorder DFS (subtree intervals) */
    int *stk = new int[n + 2];
    int sp = 0, cnt = 0;
    for (int i = 1; i <= n; i++) par[i][0] = 0;
    par[1][0] = 0; dep[1] = 0;
    stk[sp++] = 1;
    while (sp) {
        int u = stk[--sp];
        tin[u] = ++cnt; ordv[cnt] = u;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == par[u][0]) continue;
            par[v][0] = u; dep[v] = dep[u] + 1;
            stk[sp++] = v;
        }
    }
    for (int i = 1; i <= n; i++) sz[i] = 1;
    for (int i = cnt; i >= 2; i--) sz[par[ordv[i]][0]] += sz[ordv[i]];
    for (int i = 1; i <= n; i++) toutv[i] = tin[i] + sz[i] - 1;
    tin[0] = 0; toutv[0] = 0;
    for (int j = 1; j < LOG; j++)
        for (int v = 1; v <= n; v++) par[v][j] = par[par[v][j - 1]][j - 1];

    /* value compression */
    vector<int> allv;
    allv.reserve(n + q);
    for (int i = 1; i <= n; i++) allv.push_back(initv[i]);
    /* read operations once, store raw */
    vector<int> ok(q), oa(q), ob(q);
    for (int i = 0; i < q; i++) {
        scanf("%d %d %d", &ok[i], &oa[i], &ob[i]);
        if (ok[i] == 0) allv.push_back(ob[i]);
    }
    sort(allv.begin(), allv.end());
    allv.erase(unique(allv.begin(), allv.end()), allv.end());
    K = (int)allv.size();

    /* initial modifications */
    for (int v = 1; v <= n; v++) {
        int idx = int(lower_bound(allv.begin(), allv.end(), initv[v]) - allv.begin()) + 1;
        Ev e; e.kind = 0; e.a = v; e.b = idx; e.c = 1; e.d = 0; e.k = 0; e.id = 0;
        evs.push_back(e);
        valcur[v] = initv[v];
    }

    int qid = 0;
    for (int i = 0; i < q; i++) {
        int k = ok[i], a = oa[i], b = ob[i];
        if (k == 0) {
            int oldi = int(lower_bound(allv.begin(), allv.end(), valcur[a]) - allv.begin()) + 1;
            int newi = int(lower_bound(allv.begin(), allv.end(), b) - allv.begin()) + 1;
            Ev e; e.kind = 0; e.a = a; e.b = oldi; e.c = -1; e.d = 0; e.k = 0; e.id = 0;
            evs.push_back(e);
            e.b = newi; e.c = 1;
            evs.push_back(e);
            valcur[a] = b;
        } else {
            int l = lca_node(a, b);
            int len = dep[a] + dep[b] - 2 * dep[l] + 1;
            if (k > len) {
                ans[qid] = -1;
            } else {
                int ks = len - k + 1;           /* k-th largest == ks-th smallest */
                Ev e; e.kind = 1;
                e.a = tin[a]; e.b = tin[b]; e.c = tin[l];
                e.d = int(lower_bound(allv.begin(), allv.end(), valcur[l]) - allv.begin()) + 1;
                e.k = ks; e.id = qid;
                evs.push_back(e);
            }
            qid++;
        }
    }

    vector<int> ids(evs.size());
    for (size_t i = 0; i < ids.size(); i++) ids[i] = (int)i;
    if (K > 0 && !ids.empty()) solve(1, K, ids, qid);

    for (int i = 0; i < qid; i++) {
        if (ans[i] == -1) printf("invalid request!\n");
        else printf("%d\n", allv[ans[i] - 1]);
    }
    return 0;
}
