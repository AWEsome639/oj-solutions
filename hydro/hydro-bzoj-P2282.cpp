#include <bits/stdc++.h>
using namespace std;
const int MAXN = 300005;
static vector<pair<int,int>> adj[MAXN];
static long long distA[MAXN], distB[MAXN];
static int parA[MAXN], parW[MAXN], parTmp[MAXN];
static int stkNode[MAXN], stkPar[MAXN];
static long long stkDist[MAXN];
static int path_[MAXN];
static long long pathDist[MAXN], h[MAXN];

static void calc(int src, long long *dist, int *par, int *parw) {
    int top = 0;
    stkNode[top++] = src;
    par[src] = 0; dist[src] = 0;
    if (parw) parw[src] = 0;
    while (top) {
        int u = stkNode[--top];
        for (auto &e : adj[u]) {
            int v = e.first, w = e.second;
            if (v == par[u]) continue;
            par[v] = u;
            dist[v] = dist[u] + w;
            if (parw) parw[v] = w;
            stkNode[top++] = v;
        }
    }
}

int main() {
    int n;
    long long s;
    if (scanf("%d %lld", &n, &s) != 2) return 0;
    for (int i = 0; i < n - 1; ++i) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    calc(1, distA, parTmp, nullptr);
    int A = 1;
    for (int i = 2; i <= n; ++i) if (distA[i] > distA[A]) A = i;
    calc(A, distB, parA, parW);
    int B = 1;
    for (int i = 2; i <= n; ++i) if (distB[i] > distB[B]) B = i;
    int plen = 0;
    for (int cur = B; cur != 0; cur = parA[cur]) path_[plen++] = cur;
    reverse(path_, path_ + plen);
    pathDist[0] = 0;
    for (int i = 1; i < plen; ++i) pathDist[i] = pathDist[i-1] + parW[path_[i]];

    for (int i = 0; i < plen; ++i) {
        int u = path_[i];
        int prev = (i > 0) ? path_[i-1] : 0;
        int nxt = (i + 1 < plen) ? path_[i+1] : 0;
        long long best = 0;
        for (auto &e : adj[u]) {
            int v = e.first, w = e.second;
            if (v == prev || v == nxt) continue;
            int top = 0;
            stkNode[top] = v; stkPar[top] = u; stkDist[top] = w; top++;
            while (top) {
                --top;
                int x = stkNode[top], p = stkPar[top];
                long long d = stkDist[top];
                if (d > best) best = d;
                for (auto &e2 : adj[x]) {
                    int y = e2.first, w2 = e2.second;
                    if (y == p) continue;
                    stkNode[top] = y; stkPar[top] = x; stkDist[top] = d + w2; top++;
                }
            }
        }
        h[i] = best;
    }

    long long total = pathDist[plen-1];
    long long ans = LLONG_MAX;
    static int dq[MAXN];
    int qh = 0, qt = 0;
    int l = 0;
    for (int r = 0; r < plen; ++r) {
        while (qt > qh && h[dq[qt-1]] <= h[r]) --qt;
        dq[qt++] = r;
        while (l <= r && pathDist[r] - pathDist[l] > s) {
            if (dq[qh] == l) ++qh;
            ++l;
        }
        if (l <= r) {
            long long maxh = h[dq[qh]];
            long long leftd = pathDist[l];
            long long rightd = total - pathDist[r];
            long long cur = max(maxh, max(leftd, rightd));
            if (cur < ans) ans = cur;
        }
    }
    printf("%lld\n", ans);
    return 0;
}
