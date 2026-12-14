#include <bits/stdc++.h>
using namespace std;

const int inf = 1e8 + 7;
const int N = 505;
const int M = 20005;

int C, n, m, b[N], S, T;
int head[N], a[N][N], AA[N], s[N], t[N], ff[N], mcp[N], cur[N], dep[N], cnt;

struct E { int to, next, w; } e[M << 1];
queue<int> q;

void add(int x, int y, int z) {
    e[++cnt] = (E){y, head[x], z}; head[x] = cnt;
    e[++cnt] = (E){x, head[y], 0}; head[y] = cnt;
}

bool bfs() {
    while (!q.empty()) q.pop();
    q.push(S);
    memset(dep, 0, sizeof(dep));
    dep[S] = 1;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (int i = head[u]; i; i = e[i].next) {
            int v = e[i].to;
            if (!dep[v] && e[i].w) { dep[v] = dep[u] + 1; q.push(v); }
        }
    }
    return dep[T] != 0;
}

int dfs(int x, int dist) {
    if (x == T) return dist;
    int flow = 0;
    for (int &i = cur[x]; i; i = e[i].next) {
        int v = e[i].to;
        if ((dep[v] == dep[x] + 1) && e[i].w) {
            int di = dfs(v, min(dist, e[i].w));
            e[i].w -= di; e[i ^ 1].w += di;
            dist -= di; flow += di;
            if (!dist) break;
        }
    }
    return flow;
}

int dinic() {
    int ans = 0;
    while (bfs()) {
        memcpy(cur, head, sizeof(head));
        int di;
        while (di = dfs(S, inf)) ans += di;
    }
    return ans;
}

void init() {
    memset(head, 0, sizeof(head));
    cnt = 1;
    S = 0; T = n + m + 10;
    for (int i = 1; i <= n; ++i) add(S, i, 1);
    for (int i = 1; i <= m; ++i) add(i + n, T, b[i]);
    memcpy(mcp, head, sizeof(head));
}

int main() {
    int qwq; scanf("%d %d", &qwq, &C);
    while (qwq--) {
        scanf("%d %d", &n, &m);
        for (int i = 1; i <= m; ++i) scanf("%d", &b[i]);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j) scanf("%d", &a[i][j]);
        for (int i = 1; i <= n; ++i) scanf("%d", &s[i]);

        init();
        int flow = 0, bef = 0;
        for (int i = 1; i <= n; ++i) {
            int id = m + 1, rnt = cnt;
            for (int j = 1; j <= m; ++j) {
                for (int k = 1; k <= m; ++k)
                    if (a[i][k] == j) add(i, k + n, 1);
                flow += dinic();
                if (flow != bef) { id = j; bef = flow; break; }
                else { cnt = rnt; memcpy(head, mcp, sizeof(head)); }
            }
            AA[i] = flow; t[i] = id;
            memcpy(mcp, head, sizeof(head));
        }
        for (int i = 1; i <= n; ++i) printf("%d ", t[i]);
        puts("");
        for (int i = 1; i <= n; ++i) {
            init();
            for (int j = 1; j <= m; ++j)
                if (a[i][j] && a[i][j] <= s[i]) add(i, j + n, 1);
            flow = dinic();
            if (!flow) { ff[i] = i; continue; }
            for (int j = 1; j < i; ++j) {
                for (int k = 1; k <= m; ++k)
                    if (a[j][k] == t[j]) add(j, k + n, 1);
                flow += dinic();
                if (flow != AA[j] + 1) { ff[i] = i - j; break; }
            }
        }
        for (int i = 1; i <= n; ++i) printf("%d ", ff[i]);
        puts("");
        memset(ff, 0, sizeof(ff));
    }
    return 0;
}
// Time: O(n^2 m sqrt(n) C), Memory: O(nm)
