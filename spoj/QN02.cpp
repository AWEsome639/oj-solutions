#include <bits/stdc++.h>
using namespace std;

// Disjoint Set Union (union-find): union by size plus path halving.
// Friends are symmetric and transitive, so every connected component
// of the friend graph is exactly one "friendship group".
static int par[100005];
static int sz[100005];

static int findRoot(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];   // path halving keeps the tree flat
        x = par[x];
    }
    return x;
}

static void uniteSets(int a, int b) {
    a = findRoot(a);
    b = findRoot(b);
    if (a == b) return;         // already in the same group
    if (sz[a] < sz[b]) swap(a, b); // attach the smaller tree under the bigger one
    par[b] = a;
    sz[a] += sz[b];
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;

    for (int i = 0; i < n; ++i) {
        par[i] = i;             // every student starts alone
        sz[i] = 1;
    }

    for (int i = 0; i < m; ++i) {
        int a, b;
        if (scanf("%d %d", &a, &b) != 2) return 0;
        uniteSets(a, b);        // a == b is harmless
    }

    int q;
    if (scanf("%d", &q) != 1) return 0;

    while (q-- > 0) {
        int c, d;
        if (scanf("%d %d", &c, &d) != 2) return 0;
        puts(findRoot(c) == findRoot(d) ? "YES" : "NO");
    }

    return 0;
}
