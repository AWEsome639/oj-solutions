#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], wa[2 * MAXN], wb[2 * MAXN];
static int ecnt = 0;
static int parent_[MAXN], pedge[MAXN], nelig[MAXN], cap_[MAXN];
static long long pathA[MAXN], pathB[MAXN], downA[MAXN];
static long long Rv[MAXN];
static int order[MAXN];
static int N;
static long long K;

static inline void addEdge(int u, int v, int a, int b) {
    to[ecnt] = v; wa[ecnt] = a; wb[ecnt] = b; nxt[ecnt] = head[u]; head[u] = ecnt++;
}

static inline long long maxll(long long a, long long b) { return a > b ? a : b; }

static bool feasible(long long T) {
    long long cost = 0;
    Rv[order[0]] = 0;
    for (int i = 0; i < N; i++) {
        int u = order[i];
        if (nelig[u] == 0) {
            if (pathA[u] - T - Rv[u] > 0) return false;
            continue;
        }
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == parent_[u]) continue;
            long long need = pathA[v] + downA[v] - T - Rv[u];
            long long r = 0;
            if (need > 0) {
                r = need < (long long)cap_[v] ? need : (long long)cap_[v];
                cost += r;
                if (cost > K) return false;
            }
            Rv[v] = Rv[u] + r;
        }
    }
    return true;
}

static char ibuf[1 << 24];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) { ilen = fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (!ilen) return -1; }
    return ibuf[ipos++];
}
static inline long long readInt(int &c) {
    while (c >= 0 && (c < '0' || c > '9')) c = gc();
    long long r = 0;
    while (c >= '0' && c <= '9') { r = r * 10 + (c - '0'); c = gc(); }
    return r;
}

int main() {
    int c = gc();
    N = (int)readInt(c);
    K = readInt(c);
    memset(head, -1, sizeof(head));
    memset(nelig, 0, sizeof(nelig));
    for (int i = 0; i < N - 1; i++) {
        int x = (int)readInt(c), y = (int)readInt(c);
        int a = (int)readInt(c), b = (int)readInt(c);
        addEdge(x, y, a, b);
        addEdge(y, x, a, b);
    }
    static int stk[MAXN];
    int top = 0;
    stk[top++] = 1;
    parent_[1] = 0; pedge[1] = -1; cap_[1] = 0;
    pathA[1] = 0; pathB[1] = 0;
    int ordn = 0;
    while (top) {
        int u = stk[--top];
        order[ordn++] = u;
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == parent_[u]) continue;
            parent_[v] = u;
            pedge[v] = e;
            cap_[v] = wa[e] - wb[e];
            pathA[v] = pathA[u] + wa[e];
            pathB[v] = pathB[u] + wb[e];
            nelig[u]++;
            stk[top++] = v;
        }
    }
    for (int i = 0; i < N; i++) downA[i] = 0;
    long long hi = 0, lo = 0;
    for (int i = 0; i < N; i++) {
        int u = order[i];
        if (nelig[u] == 0) {
            if (pathA[u] > hi) hi = pathA[u];
            if (pathB[u] > lo) lo = pathB[u];
        }
    }
    for (int i = N - 1; i >= 0; i--) {
        int u = order[i];
        if (u != 1) {
            int p = parent_[u];
            long long cand = (long long)wa[pedge[u]] + downA[u];
            if (cand > downA[p]) downA[p] = cand;
        }
    }
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (feasible(mid)) hi = mid; else lo = mid + 1;
    }
    printf("%lld\n", lo);
    return 0;
}
