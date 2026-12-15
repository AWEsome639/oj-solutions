#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 20005;
static const int MAXE = 200005; /* 2 * m, m <= 1e5 */

int n, m;
int headArr[MAXN], nxt[MAXE], toArr[MAXE], ecnt;
int dfn[MAXN], lowArr[MAXN], timerTag;
bool isCut[MAXN];

void addEdge(int u, int v) {
    toArr[ecnt] = v;
    nxt[ecnt] = headArr[u];
    headArr[u] = ecnt;
    ecnt++;
}

/* pe is the edge index used to enter u; pe ^ 1 is its reverse edge. */
void dfs(int u, int pe) {
    dfn[u] = lowArr[u] = ++timerTag;
    int child = 0;
    for (int e = headArr[u]; e != -1; e = nxt[e]) {
        if (e == (pe ^ 1)) continue;
        int v = toArr[e];
        if (!dfn[v]) {
            child++;
            dfs(v, e);
            if (lowArr[v] < lowArr[u]) lowArr[u] = lowArr[v];
            if (pe != -1 && lowArr[v] >= dfn[u]) isCut[u] = true;
        } else {
            if (dfn[v] < lowArr[u]) lowArr[u] = dfn[v];
        }
    }
    if (pe == -1 && child > 1) isCut[u] = true;
}

int main() {
    if (scanf("%d %d", &n, &m) != 2) return 0;
    for (int i = 1; i <= n; i++) headArr[i] = -1;
    ecnt = 0;
    for (int i = 0; i < m; i++) {
        int x, y;
        scanf("%d %d", &x, &y);
        addEdge(x, y);
        addEdge(y, x);
    }
    for (int i = 1; i <= n; i++) {
        if (!dfn[i]) dfs(i, -1);
    }
    vector<int> res;
    for (int i = 1; i <= n; i++) {
        if (isCut[i]) res.push_back(i);
    }
    printf("%d\n", (int)res.size());
    for (size_t i = 0; i < res.size(); i++) {
        if (i) printf(" ");
        printf("%d", res[i]);
    }
    printf("\n");
    return 0;
}
