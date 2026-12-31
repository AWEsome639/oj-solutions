#include <cstdio>
#include <cstring>

static int par[305];
static int deg[305];

static int find(int x) {
    while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; }
    return x;
}

int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        for (int i = 1; i <= 300; ++i) { par[i] = i; deg[i] = 0; }
        int i, j, edges = 0;
        while (scanf("%d %d", &i, &j) == 2) {
            if (i == -1 && j == -1) break;
            ++deg[i]; ++deg[j]; ++edges;
            int a = find(i), b = find(j);
            if (a != b) par[a] = b;
        }
        int ok = 1;
        if (edges > 0) {
            int root = -1;
            for (int v = 1; v <= 300; ++v) {
                if (deg[v] == 0) continue;
                if (deg[v] % 2) { ok = 0; break; }
                int r = find(v);
                if (root < 0) root = r;
                else if (r != root) { ok = 0; break; }
            }
            if (ok && deg[n] == 0) ok = 0;
        }
        printf("%s\n", ok ? "YES" : "NO");
    }
    return 0;
}
