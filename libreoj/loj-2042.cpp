// LOJ 2042 「CQOI2016」不同的最小割
// Gomory-Hu 树: n-1 次最小割，树上每条边的权就是那对点的最小割；
// 任意对的最小割 = 树上路径最小边权 => 答案 = 树上不同边权的个数。
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXN = 1005;
static int N, M;
static int to[MAXN * 40], nxtE[MAXN * 40], capA[MAXN * 40], initCap[MAXN * 40];
static int head[MAXN], nE;
static int lvl[MAXN], it_[MAXN], qbuf[MAXN * 4];

static void addUndirected(int u, int v, int w) {
    to[nE] = v; capA[nE] = w; nxtE[nE] = head[u]; head[u] = nE++;
    to[nE] = u; capA[nE] = w; nxtE[nE] = head[v]; head[v] = nE++;
}

static bool bfs(int s, int t) {
    memset(lvl, -1, sizeof(int) * (N + 1));
    int qh = 0, qt = 0;
    qbuf[qt++] = s; lvl[s] = 0;
    while (qh < qt) {
        int u = qbuf[qh++];
        int lu = lvl[u] + 1;
        for (int e = head[u]; e != -1; e = nxtE[e]) {
            int v = to[e];
            if (capA[e] > 0 && lvl[v] < 0) {
                lvl[v] = lu;
                if (v == t) return true;
                qbuf[qt++] = v;
            }
        }
    }
    return lvl[t] >= 0;
}
static int dfs(int u, int t, int f) {
    if (u == t) return f;
    for (int &e = it_[u]; e != -1; e = nxtE[e]) {
        int v = to[e];
        if (capA[e] > 0 && lvl[v] == lvl[u] + 1) {
            int d = dfs(v, t, f < capA[e] ? f : capA[e]);
            if (d > 0) { capA[e] -= d; capA[e ^ 1] += d; return d; }
        }
    }
    lvl[u] = -1;
    return 0;
}
static ll maxflow(int s, int t) {
    memcpy(capA, initCap, sizeof(int) * nE);
    ll f = 0;
    while (bfs(s, t)) {
        memcpy(it_, head, sizeof(int) * (N + 1));
        while (int d = dfs(s, t, 1 << 30)) f += d;
    }
    return f;
}

int main() {
    scanf("%d %d", &N, &M);
    memset(head, -1, sizeof(head));
    nE = 0;
    for (int i = 0; i < M; i++) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        addUndirected(u, v, w);
    }
    memcpy(initCap, capA, sizeof(int) * nE);
    vector<int> par(N + 1, 1);
    vector<ll> flow(N + 1, 0);
    vector<char> inS(N + 1, 0);
    par[1] = 1;
    for (int s = 2; s <= N; s++) {
        int t = par[s];
        ll f = maxflow(s, t);
        // 残量图上从 s 可达的集合
        memset(&inS[0], 0, N + 1);
        int qh = 0, qt = 0;
        qbuf[qt++] = s; inS[s] = 1;
        while (qh < qt) {
            int u = qbuf[qh++];
            for (int e = head[u]; e != -1; e = nxtE[e])
                if (capA[e] > 0 && !inS[to[e]]) { inS[to[e]] = 1; qbuf[qt++] = to[e]; }
        }
        for (int i = s + 1; i <= N; i++)
            if (par[i] == t && inS[i]) par[i] = s;
        if (inS[par[t]]) {
            par[s] = par[t];
            par[t] = s;
            flow[s] = flow[t];
            flow[t] = f;
        } else flow[s] = f;
    }
    vector<ll> vals;
    vals.reserve(N);
    for (int i = 2; i <= N; i++) vals.push_back(flow[i]);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    printf("%d\n", (int)vals.size());
    return 0;
}
