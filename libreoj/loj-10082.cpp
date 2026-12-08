// LOJ #10082 Word Rings (ybt 3.3 example 1, original CEOI 2005)
// n strings; A can be followed by B iff last 2 chars of A == first 2 chars of B.
// Find the maximum average length of a cycle. Print "No solution" if none.
// Build a graph on the 26*26 = 676 two-letter codes. Each string is an edge
// from its first two letters to its last two letters with weight = |s|.
// Binary search X; ask whether some cycle has sum(|s|)/count > X
// i.e. sum(|s| - X) > 0, a positive cycle. Detect with SPFA.
#include <cstdio>
#include <cstring>
#include <cmath>

static const int V = 676;          // 26*26
static const int MAXE = 100005;

static int head[V], nxt[MAXE], to[MAXE], len0[MAXE];
static double wt[MAXE];
static int ecnt;

static void addEdge(int u, int v, int len) {
    to[ecnt] = v; len0[ecnt] = len; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

static int que[V * V];
static double dist[V];
static int cnt[V];
static char inq[V];

// Positive-cycle detection.  Nodes with no outgoing edge are harmless.
static bool hasPositiveCycle(double mid) {
    int qh = 0, qt = 0;
    for (int e = 0; e < ecnt; ++e) wt[e] = (double)len0[e] - mid;
    for (int i = 0; i < V; ++i) {
        dist[i] = 0.0; cnt[i] = 0; inq[i] = 0;
        if (head[i] != -1) { que[qt++] = i; inq[i] = 1; }
    }
    while (qh < qt) {
        int u = que[qh++];
        inq[u] = 0;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            double nd = dist[u] + wt[e];
            if (nd > dist[v] + 1e-12) {
                dist[v] = nd;
                cnt[v] = cnt[u] + 1;
                if (cnt[v] >= V) return true;
                if (!inq[v]) {
                    if (qt >= V * V) return true;
                    que[qt++] = v; inq[v] = 1;
                }
            }
        }
    }
    return false;
}

int main() {
    int n;
    static char buf[1005];
    while (scanf("%d", &n) == 1 && n) {
        memset(head, -1, sizeof(head));
        ecnt = 0;
        int maxLen = 0;
        for (int i = 0; i < n; ++i) {
            scanf("%s", buf);
            int len = (int)strlen(buf);
            if (len < 2) continue;
            int a = (buf[0] - 'a') * 26 + (buf[1] - 'a');
            int b = (buf[len - 2] - 'a') * 26 + (buf[len - 1] - 'a');
            addEdge(a, b, len);
            if (len > maxLen) maxLen = len;
        }
        if (ecnt == 0) { printf("No solution\n"); continue; }

        double lo = 0.0, hi = (double)maxLen;
        if (!hasPositiveCycle(lo)) { printf("No solution\n"); continue; }
        // invariant: lo is feasible (positive cycle exists), hi may not be
        for (int it = 0; it < 45; ++it) {
            double mid = (lo + hi) * 0.5;
            if (hasPositiveCycle(mid)) lo = mid; else hi = mid;
        }
        printf("%.2f\n", floor(lo * 100.0 + 1e-9) / 100.0);
    }
    return 0;
}
