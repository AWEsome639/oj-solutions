#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200005;
const int LOG = 18;

int N, M, Q;
vector<int> edges[MAXN];
int p[MAXN][LOG], d[MAXN];
int numInters[MAXN], psInters[MAXN];
map<pair<int,int>, int> MP;

void dfs(int i, int par, int depth) {
    p[i][0] = par;
    d[i] = depth;
    for (int v : edges[i]) {
        if (v == par) continue;
        dfs(v, i, depth + 1);
    }
}

void dfsSum(int i, int ps) {
    psInters[i] = ps;
    for (int v : edges[i]) {
        if (v == p[i][0]) continue;
        dfsSum(v, ps + numInters[v]);
    }
}

int lca(int a, int b) {
    if (d[a] < d[b]) swap(a, b);
    int diff = d[a] - d[b];
    for (int j = 0; j < LOG; j++)
        if (diff >> j & 1) a = p[a][j];
    if (a == b) return a;
    for (int j = LOG - 1; j >= 0; j--)
        if (p[a][j] != p[b][j]) { a = p[a][j]; b = p[b][j]; }
    return p[a][0];
}

int topEdge(int top, int bot) {
    if (top == bot) return -1;
    int diff = d[bot] - d[top] - 1;
    for (int j = 0; j < LOG; j++)
        if (diff >> j & 1) bot = p[bot][j];
    return bot;
}

int main() {
    scanf("%d %d", &N, &M);
    for (int i = 0; i < N - 1; i++) {
        int u, v; scanf("%d %d", &u, &v);
        edges[u].push_back(v);
        edges[v].push_back(u);
    }
    dfs(1, 1, 0);
    for (int j = 1; j < LOG; j++)
        for (int i = 1; i <= N; i++)
            p[i][j] = p[p[i][j-1]][j-1];

    Q = M - (N - 1);
    vector<int> ex(Q), ey(Q), anc(Q);
    long long ans = 0;
    for (int i = 0; i < Q; i++) {
        int x, y; scanf("%d %d", &x, &y);
        ex[i] = x; ey[i] = y;
        anc[i] = lca(x, y);
        int topx = topEdge(anc[i], x);
        int topy = topEdge(anc[i], y);
        if (topx != -1) {
            ans -= numInters[topx] + 1;
            numInters[topx]++;
        }
        if (topy != -1) {
            ans -= numInters[topy] + 1;
            numInters[topy]++;
        }
        if (topx != -1 && topy != -1) {
            if (topx > topy) swap(topx, topy);
            ans -= MP[{topx, topy}];
            MP[{topx, topy}]++;
        }
    }
    dfsSum(1, 0);
    for (int i = 0; i < Q; i++)
        ans += psInters[ex[i]] + psInters[ey[i]] - 2LL * psInters[anc[i]];
    printf("%lld\n", ans);
    return 0;
}
// Time: O(M log N), Memory: O(N log N)
