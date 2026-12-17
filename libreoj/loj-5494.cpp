#include <bits/stdc++.h>
using namespace std;

static char ibuf[1 << 16];
static int ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen == 0) return -1; }
    return ibuf[ipos++];
}
static inline int readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) { if (c == -1) return 0; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

int main() {
    int n = readInt();
    int m = readInt();
    if (n <= 0) return 0;
    int N = n + 1;
    const int CAP = 36501; // >= CAP means more than 36500 routes

    // Reverse CSR: for each target v, list of sources u with edge u -> v.
    vector<int> cnt(N + 2, 0);
    vector<int> src(m), dst(m);
    for (int i = 0; i < m; i++) {
        int a = readInt(), b = readInt();
        src[i] = a; dst[i] = b;
        cnt[b]++;
    }
    for (int i = 1; i <= N; i++) cnt[i] += cnt[i - 1];
    vector<int> rto(m);
    for (int i = m - 1; i >= 0; i--) {
        int b = dst[i];
        rto[--cnt[b]] = src[i];
    }
    cnt[N + 1] = m;

    // repurpose src/dst buffers (avoid keeping freed heap pages)
    vector<int> outdeg; outdeg.swap(src); outdeg.assign(N + 1, 0);
    vector<int> F; F.swap(dst); F.assign(N + 1, 0);
    vector<unsigned char> reachR(N + 1, 0);
    vector<int> q(N + 1);

    // reverse BFS from main building N
    int qh = 0, qt = 0;
    reachR[N] = 1; q[qt++] = N;
    while (qh < qt) {
        int u = q[qh++];
        for (int i = cnt[u]; i < cnt[u + 1]; i++) {
            int p = rto[i];
            if (!reachR[p]) { reachR[p] = 1; q[qt++] = p; }
        }
    }
    int totalR = qt;

    // outdegree inside reachR subgraph
    for (int u = 1; u <= N; u++) {
        if (!reachR[u]) continue;
        for (int i = cnt[u]; i < cnt[u + 1]; i++) {
            int p = rto[i];
            if (reachR[p]) outdeg[p]++;
        }
    }

    // Sink peeling (Kahn on outdegree) + DP accumulated backwards.
    F[N] = 1;
    qh = 0; qt = 0;
    for (int u = 1; u <= N; u++) if (reachR[u] && outdeg[u] == 0) q[qt++] = u;
    while (qh < qt) {
        int u = q[qh++];
        int fu = F[u];
        for (int i = cnt[u]; i < cnt[u + 1]; i++) {
            int p = rto[i];
            if (!reachR[p] || outdeg[p] == 0) continue;
            int val = F[p] + fu;
            if (val >= CAP) val = CAP;
            F[p] = val;
            if (--outdeg[p] == 0) q[qt++] = p;
        }
    }
    int removed = qt;

    bool always = (removed < totalR);
    if (!always) {
        for (int u = 1; u <= n; u++) if (reachR[u] && F[u] >= CAP) { always = true; break; }
    }

    if (always) {
        int cntList = 0;
        for (int u = 1; u <= n; u++) {
            if (!reachR[u]) continue;
            if (outdeg[u] > 0 || F[u] >= CAP) cntList++;
        }
        printf("zawsze\n%d\n", cntList);
        int printed = 0;
        for (int u = 1; u <= n; u++) {
            if (!reachR[u]) continue;
            if (outdeg[u] > 0 || F[u] >= CAP) {
                if (printed++) putchar(' ');
                printf("%d", u);
            }
        }
        putchar('\n');
        return 0;
    }

    int best = -1;
    for (int u = 1; u <= n; u++) if (reachR[u] && F[u] > best) best = F[u];
    if (best < 0) best = 0;
    int cntList = 0;
    for (int u = 1; u <= n; u++) if (reachR[u] && F[u] == best) cntList++;
    printf("%d\n%d\n", best, cntList);
    int printed = 0;
    for (int u = 1; u <= n; u++) if (reachR[u] && F[u] == best) {
        if (printed++) putchar(' ');
        printf("%d", u);
    }
    putchar('\n');
    return 0;
}
