// BZOJ P1103 / POI2007 MEG-Megalopolis
// A tree rooted at village 1. Every road starts as a dirt road (weight 1).
//   A x y : the road (x,y) is rebuilt into a highway (weight becomes 0)
//   W a   : number of dirt roads on the path 1 -> a
// Euler tour makes every subtree a contiguous range; a converted road only
// affects the subtree below it, so a Fenwick tree with range-add / point-query
// answers both operations in O(log n).
#include <cstdio>

static const int MAXN = 250005;

int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], ecnt;
int par[MAXN], dep[MAXN], tin[MAXN], sz[MAXN], ord[MAXN];
int stk[MAXN], bit[MAXN];
int n;

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i < n; i++) {
        int a, b;
        if (scanf("%d%d", &a, &b) != 2) break;
        to[++ecnt] = b; nxt[ecnt] = head[a]; head[a] = ecnt;
        to[++ecnt] = a; nxt[ecnt] = head[b]; head[b] = ecnt;
    }
    // iterative preorder DFS: tin[] is a DFS order, so each subtree is a range
    int top = 0, timer = 0;
    stk[top++] = 1; par[1] = 0; dep[1] = 0;
    while (top) {
        int u = stk[--top];
        tin[u] = ++timer;
        ord[timer] = u;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            par[v] = u; dep[v] = dep[u] + 1; stk[top++] = v;
        }
    }
    for (int i = 1; i <= n; i++) sz[i] = 1;
    for (int i = n; i >= 2; i--) sz[par[ord[i]]] += sz[ord[i]];

    int m;
    if (scanf("%d", &m) != 1) return 0;
    int events = n + m - 1;
    for (int k = 0; k < events; k++) {
        char op;
        if (scanf(" %c", &op) != 1) break;
        if (op == 'A') {
            int x, y;
            if (scanf("%d%d", &x, &y) != 2) break;
            // exactly one endpoint is the parent of the other; the child owns the road
            int c = (par[x] == y) ? x : y;
            int l = tin[c], r = l + sz[c] - 1;
            for (int i = l; i <= n; i += i & -i) bit[i] -= 1;
            if (r < n)
                for (int i = r + 1; i <= n; i += i & -i) bit[i] += 1;
        } else {
            int a, s;
            if (scanf("%d", &a) != 1) break;
            s = dep[a];
            for (int i = tin[a]; i > 0; i -= i & -i) s += bit[i];
            printf("%d\n", s);
        }
    }
    return 0;
}
