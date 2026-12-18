#include <bits/stdc++.h>
using namespace std;

const int MAXN = 300005;
int n;
char s[MAXN];
int sa[MAXN], rk_[MAXN], he[MAXN];

/* Build suffix array: doubling + counting sort, O(n log n) */
void build_sa() {
    static int x[MAXN], y[MAXN], c[MAXN];
    int m = 256;
    for (int i = 0; i < m; i++) c[i] = 0;
    for (int i = 0; i < n; i++) c[x[i] = (unsigned char)s[i]]++;
    for (int i = 1; i < m; i++) c[i] += c[i - 1];
    for (int i = n - 1; i >= 0; i--) sa[--c[x[i]]] = i;
    for (int k = 1;; k <<= 1) {
        int p = 0;
        int start = (n - k > 0) ? (n - k) : 0;
        for (int i = start; i < n; i++) y[p++] = i;
        for (int i = 0; i < n; i++) if (sa[i] >= k) y[p++] = sa[i] - k;
        for (int i = 0; i < m; i++) c[i] = 0;
        for (int i = 0; i < n; i++) c[x[y[i]]]++;
        for (int i = 1; i < m; i++) c[i] += c[i - 1];
        for (int i = n - 1; i >= 0; i--) sa[--c[x[y[i]]]] = y[i];
        swap(x, y);
        p = 1;
        x[sa[0]] = 0;
        for (int i = 1; i < n; i++) {
            int a1 = sa[i - 1], a2 = sa[i];
            int v1 = (a1 + k < n) ? y[a1 + k] : -1;
            int v2 = (a2 + k < n) ? y[a2 + k] : -1;
            x[a2] = (y[a1] == y[a2] && v1 == v2) ? (p - 1) : (p++);
        }
        m = p;
        if (p >= n) break;
    }
    for (int i = 0; i < n; i++) rk_[sa[i]] = i;
}

/* Kasai: he[i] = lcp(suffix sa[i-1], suffix sa[i]) */
void build_lcp() {
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (rk_[i] == 0) { k = 0; continue; }
        if (k) k--;
        int j = sa[rk_[i] - 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) k++;
        he[rk_[i]] = k;
    }
}

static int par[MAXN], sz[MAXN];
static long long mx[MAXN], mn[MAXN];
static int head[MAXN], nxt[MAXN];

int find(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    scanf("%s", s);
    static long long a[MAXN];
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);

    build_sa();
    build_lcp();

    /* Bucket the adjacent-suffix edges by their lcp value */
    for (int i = 0; i < n; i++) head[i] = -1;
    for (int i = 1; i < n; i++) {
        nxt[i] = head[he[i]];
        head[he[i]] = i;
    }

    for (int i = 0; i < n; i++) {
        par[i] = i;
        sz[i] = 1;
        mx[i] = mn[i] = a[sa[i]];
    }

    static long long ansCnt[MAXN], ansBest[MAXN];
    long long total = 0, best = LLONG_MIN;

    /* Sweep r from n-1 down to 0, merging all edges whose lcp equals r */
    for (int r = n - 1; r >= 0; r--) {
        for (int e = head[r]; e != -1; e = nxt[e]) {
            int u = find(e - 1), v = find(e);
            if (u == v) continue;
            total += (long long)sz[u] * (long long)sz[v];
            long long cand1 = mx[u] * mx[v];
            long long cand2 = mn[u] * mn[v];
            long long cand = cand1 > cand2 ? cand1 : cand2;
            if (cand > best) best = cand;
            if (sz[u] < sz[v]) swap(u, v);
            par[v] = u;
            sz[u] += sz[v];
            if (mx[v] > mx[u]) mx[u] = mx[v];
            if (mn[v] < mn[u]) mn[u] = mn[v];
        }
        ansCnt[r] = total;
        ansBest[r] = (total > 0) ? best : 0;
    }

    for (int r = 0; r < n; r++) printf("%lld %lld\n", ansCnt[r], ansBest[r]);
    return 0;
}
