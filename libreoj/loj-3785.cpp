/* SDOI2011 Fire: slide a window on the diameter; answer = min max(branch depth, left tail, right tail) */
#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;

static const int MAXN = 300005;
static int head[MAXN], nxt[MAXN << 1], to[MAXN << 1], wt[MAXN << 1], ecnt = 0;
static int N;
static long long D[MAXN];
static int P[MAXN];
static int stk[MAXN];
static int onPath[MAXN];
static long long hgt[MAXN];
static long long posOnPath[MAXN];
static int dq[MAXN];

static void addEdge(int u, int v, int w) {
    to[++ecnt] = v; wt[ecnt] = w; nxt[ecnt] = head[u]; head[u] = ecnt;
    to[++ecnt] = u; wt[ecnt] = w; nxt[ecnt] = head[v]; head[v] = ecnt;
}

static int farthest(int s) {
    for (int i = 1; i <= N; ++i) D[i] = -1;
    int top = 0;
    stk[top++] = s; D[s] = 0; P[s] = 0;
    int best = s;
    while (top) {
        int u = stk[--top];
        if (D[u] > D[best]) best = u;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (D[v] < 0) { D[v] = D[u] + wt[e]; P[v] = u; stk[top++] = v; }
        }
    }
    return best;
}

int main() {
    int s;
    if (scanf("%d %d", &N, &s) != 2) return 0;
    for (int i = 1; i < N; ++i) {
        int a, b, c;
        scanf("%d %d %d", &a, &b, &c);
        addEdge(a, b, c);
    }
    if (N == 1) { printf("0\n"); return 0; }

    int u = farthest(1);
    int v = farthest(u);
    long long total = D[v];

    vector<int> path;
    for (int x = v; x != u; x = P[x]) path.push_back(x);
    path.push_back(u);
    for (int i = 0, j = (int)path.size() - 1; i < j; ++i, --j) {
        int t = path[i]; path[i] = path[j]; path[j] = t;
    }
    int m = (int)path.size();
    for (int i = 0; i <= N; ++i) onPath[i] = -1;
    for (int i = 0; i < m; ++i) { onPath[path[i]] = i; posOnPath[i] = D[path[i]]; }

    /* deepest subtree hanging off each diameter vertex */
    static int qn[MAXN], qp[MAXN];
    static long long qd[MAXN];
    for (int i = 0; i < m; ++i) {
        int p = path[i];
        hgt[i] = 0;
        for (int e = head[p]; e; e = nxt[e]) {
            int c = to[e];
            if (onPath[c] >= 0) continue;
            int top = 0;
            qn[top] = c; qp[top] = p; qd[top] = wt[e]; ++top;
            while (top) {
                --top;
                int x = qn[top], pa = qp[top];
                long long dd = qd[top];
                if (dd > hgt[i]) hgt[i] = dd;
                for (int f = head[x]; f; f = nxt[f]) {
                    int y = to[f];
                    if (y == pa) continue;
                    qn[top] = y; qp[top] = x; qd[top] = dd + wt[f]; ++top;
                }
            }
        }
    }

    long long ans = -1;
    int r = -1, hq = 0, tq = 0;
    for (int l = 0; l < m; ++l) {
        while (r + 1 < m && posOnPath[r + 1] - posOnPath[l] <= (long long)s) {
            ++r;
            while (tq > hq && hgt[dq[tq - 1]] <= hgt[r]) --tq;
            dq[tq++] = r;
        }
        while (hq < tq && dq[hq] < l) ++hq;
        if (r < l) continue;
        long long cand = hgt[dq[hq]];
        if (posOnPath[l] > cand) cand = posOnPath[l];
        long long tail = total - posOnPath[r];
        if (tail > cand) cand = tail;
        if (ans < 0 || cand < ans) ans = cand;
    }
    printf("%lld\n", ans < 0 ? 0 : ans);
    return 0;
}
