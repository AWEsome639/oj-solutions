#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const int MAXN = 300005;
static const int MAXM = 300005;
static const int MAXE = 600005;
static const int LOG = 20;

int n, m;
int head[MAXN], to[MAXE], nxtE[MAXE], ecnt;
ll wt[MAXE];

void addEdge(int u, int v, ll w) {
    to[ecnt] = v; wt[ecnt] = w; nxtE[ecnt] = head[u]; head[u] = ecnt++;
}

int up[MAXN][LOG];
ll dep[MAXN];
int topChild[MAXN];
int parentArr[MAXN];
int childCnt[MAXN];
int lgDepth[MAXN];
int edgeDepth[MAXN];
int order[MAXN], ordSz;

int armyNode[MAXM];
ll armyDep[MAXM];
int armyOrigin[MAXM];
int armyOrd[MAXM];      // indices sorted by dep descending
int nextSame[MAXM];     // next index in armyOrd with same origin
int firstOwn[MAXN];     // first alive index for origin
int nxtAlive[MAXM];     // DSU next alive
char aliveDead[MAXM];
char occ[MAXN], cov[MAXN], hasUncov[MAXN];

int rootChildren[MAXN], rootChildCnt;
int rootChildrenSorted[MAXN];

int findAlive(int x) {
    while (x < m && nxtAlive[x] != x) {
        nxtAlive[x] = nxtAlive[nxtAlive[x]];
        x = nxtAlive[x];
    }
    return x;
}

bool check(ll T) {
    memset(occ, 0, (size_t)(n + 1) * sizeof(char));
    memset(hasUncov, 0, (size_t)(n + 1) * sizeof(char));
    memset(cov, 0, (size_t)(n + 1) * sizeof(char));
    memset(aliveDead, 0, (size_t)m * sizeof(char));
    // place armies that cannot reach root at their highest reachable node
    for (int i = 0; i < m; i++) {
        int u = armyNode[i];
        if (armyDep[i] <= T) continue;
        int v = u;
        ll rem = T;
        for (int k = lgDepth[u]; k >= 0; k--) {
            int a = up[v][k];
            if (a != 0 && dep[v] - dep[a] <= rem) {
                rem -= dep[v] - dep[a];
                v = a;
            }
        }
        occ[v] = 1;
    }
    // bottom-up coverage
    for (int idx = ordSz - 1; idx >= 1; idx--) {
        int u = order[idx];
        char c;
        if (occ[u]) c = 1;
        else if (childCnt[u] == 0) c = 0;
        else c = (hasUncov[u] == 0);
        cov[u] = c;
        if (!c) hasUncov[parentArr[u]] = 1;
    }
    // armies that reach root
    // armyOrd sorted by dep descending; active iff dep <= T
    // firstOwn for origins
    for (int i = 0; i < rootChildCnt; i++) firstOwn[rootChildren[i]] = -1;
    for (int i = 0; i < m; i++) {
        int a = armyOrd[i];
        if (armyDep[a] <= T) {
            int o = armyOrigin[a];
            if (firstOwn[o] == -1) firstOwn[o] = i;
        }
    }
    // DSU next alive initialized: active and not dead; all active initially
    nxtAlive[m] = m;
    for (int i = m - 1; i >= 0; i--) {
        int a = armyOrd[i];
        if (armyDep[a] <= T) nxtAlive[i] = i;
        else nxtAlive[i] = nxtAlive[i + 1];
    }
    int bound = m; // first index with dep <= T - d (suffix starts earlier as d decreases)
    for (int ri = 0; ri < rootChildCnt; ri++) {
        int c = rootChildrenSorted[ri];
        if (cov[c]) continue;
        ll d = dep[c];
        ll th = T - d;
        while (bound > 0 && armyDep[armyOrd[bound - 1]] <= th) bound--;
        int c2 = findAlive(bound);
        // candidate own origin
        int c1 = firstOwn[c];
        while (c1 != -1) {
            int a = armyOrd[c1];
            if (!aliveDead[c1] && armyDep[a] <= T) break;
            c1 = nextSame[c1];
        }
        firstOwn[c] = c1;
        int pick = -1;
        if (c1 != -1 && c2 < m) {
            // rem = T - dep; smaller rem = larger dep
            if (armyDep[armyOrd[c1]] >= armyDep[armyOrd[c2]]) pick = c1;
            else pick = c2;
        } else if (c1 != -1) pick = c1;
        else if (c2 < m) pick = c2;
        else return false;
        aliveDead[pick] = 1;
        nxtAlive[pick] = findAlive(pick + 1);
    }
    return true;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    ecnt = 0;
    for (int i = 1; i <= n; i++) head[i] = -1;
    ll sumW = 0;
    for (int i = 1; i < n; i++) {
        int u, v; ll w;
        scanf("%d %d %lld", &u, &v, &w);
        addEdge(u, v, w);
        addEdge(v, u, w);
        sumW += w;
    }
    // BFS from root 1
    ordSz = 0;
    order[ordSz++] = 1;
    parentArr[1] = 0;
    dep[1] = 0;
    topChild[1] = 0;
    childCnt[1] = 0;
    edgeDepth[1] = 0; lgDepth[1] = 0;
    for (int qi = 0; qi < ordSz; qi++) {
        int u = order[qi];
        for (int e = head[u]; e != -1; e = nxtE[e]) {
            int v = to[e];
            if (v == parentArr[u]) continue;
            parentArr[v] = u;
            up[v][0] = u;
            for (int k = 1; k < LOG; k++) up[v][k] = up[up[v][k - 1]][k - 1];
            dep[v] = dep[u] + wt[e];
            topChild[v] = (u == 1 ? v : topChild[u]);
            childCnt[u]++;
            edgeDepth[v] = edgeDepth[u] + 1;
            int lg = 0; while ((1 << (lg + 1)) <= edgeDepth[v]) lg++;
            lgDepth[v] = lg;
            order[ordSz++] = v;
        }
    }
    childCnt[0] = 0;
    // root children list
    rootChildCnt = 0;
    for (int e = head[1]; e != -1; e = nxtE[e]) {
        int v = to[e];
        rootChildren[rootChildCnt++] = v;
    }
    // sort root children by dep descending
    for (int i = 0; i < rootChildCnt; i++) rootChildrenSorted[i] = rootChildren[i];
    if (rootChildCnt > 1) {
        struct Cmp {
            const ll *d;
            bool operator()(int a, int b) const { return d[a] > d[b]; }
        };
        Cmp cmp; cmp.d = dep;
        sort(rootChildrenSorted, rootChildrenSorted + rootChildCnt, cmp);
    }
    scanf("%d", &m);
    for (int i = 0; i < m; i++) {
        scanf("%d", &armyNode[i]);
        armyDep[i] = dep[armyNode[i]];
        armyOrigin[i] = topChild[armyNode[i]];
        armyOrd[i] = i;
    }
    {
        struct Cmp2 {
            const ll *d;
            const int *nodes;
            bool operator()(int a, int b) const { return d[nodes[a]] > d[nodes[b]]; }
        };
        Cmp2 cmp; cmp.d = armyDep; cmp.nodes = armyNode;
        // armyDep indexed by army id; sort indices by armyDep desc
        struct Cmp3 {
            const ll *d;
            bool operator()(int a, int b) const { return d[a] > d[b]; }
        };
        Cmp3 cmp3; cmp3.d = armyDep;
        sort(armyOrd, armyOrd + m, cmp3);
    }
    {
        // nextSame computed by scanning from end
        // need last occurrence per origin, use firstOwn temporarily
        for (int i = 0; i < rootChildCnt; i++) firstOwn[rootChildren[i]] = -1;
        for (int i = m - 1; i >= 0; i--) {
            int a = armyOrd[i];
            int o = armyOrigin[a];
            nextSame[i] = firstOwn[o];
            firstOwn[o] = i;
        }
    }
    if (m == 0) { printf("-1\n"); return 0; }
    ll lo = 0, hi = sumW;
    if (check(0)) { printf("0\n"); return 0; }
    if (!check(hi)) { printf("-1\n"); return 0; }
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (check(mid)) hi = mid;
        else lo = mid + 1;
    }
    printf("%lld\n", lo);
    return 0;
}
