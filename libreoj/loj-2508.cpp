#include <bits/stdc++.h>
using namespace std;

static const int FSBUF = 1 << 20;
static char fsbuf[FSBUF];
static int fspos = 0, fslen = 0;
static inline int fsRead() {
    if (fspos >= fslen) {
        fslen = (int)fread(fsbuf, 1, FSBUF, stdin);
        fspos = 0;
        if (fslen <= 0) return -1;
    }
    return fsbuf[fspos++];
}
static inline int fsInt() {
    int c;
    do { c = fsRead(); if (c == -1) return 0; } while (c <= ' ');
    int v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = fsRead(); }
    return v;
}

const int MAXN = 1000005;

int n, m, Q;
int key[MAXN]; // key[x] = room holding key for door x (0 means unlocked)
int head[MAXN], nxt[MAXN], to[MAXN], eNum;
int deg[MAXN];
int ord[MAXN], ordCnt;
int L[MAXN], R[MAXN];

void addEdge(int from, int t) {
    to[++eNum] = t;
    nxt[eNum] = head[from];
    head[from] = eNum;
    deg[t]++;
}

void topoSort() {
    queue<int> q;
    for (int i = 1; i <= n; i++)
        if (deg[i] == 0) q.push(i);
    while (!q.empty()) {
        int x = q.front(); q.pop();
        ord[++ordCnt] = x;
        for (int i = head[x]; i; i = nxt[i])
            if (--deg[to[i]] == 0) q.push(to[i]);
    }
}

void calc(int x) {
    int l = x, r = x;
    while (true) {
        int pl = l, pr = r;
        while (l > 1 && (!key[l - 1] || (l <= key[l - 1] && key[l - 1] <= r)))
            l = L[l - 1];
        while (r < n && (!key[r] || (l <= key[r] && key[r] <= r)))
            r = R[r + 1];
        if (pl == l && pr == r) break;
    }
    L[x] = l;
    R[x] = r;
}

int main() {
    n = fsInt(); m = fsInt(); Q = fsInt();
    for (int i = 1; i <= m; i++) {
        int x = fsInt(), y = fsInt();
        key[x] = y;
        if (y <= x) addEdge(x + 1, x);
        else addEdge(x, x + 1);
    }

    for (int i = 1; i <= n; i++) { ord[i] = i; L[i] = R[i] = i; }
    {
        mt19937 rng((unsigned)chrono::steady_clock::now().time_since_epoch().count());
        shuffle(ord + 1, ord + n + 1, rng);
    }
    for (int i = 1; i <= n; i++) calc(ord[i]);

    string out;
    for (int i = 0; i < Q; i++) {
        int s = fsInt(), t = fsInt();
        out += (L[s] <= t && t <= R[s]) ? "YES\n" : "NO\n";
    }
    cout << out;
    return 0;
}
