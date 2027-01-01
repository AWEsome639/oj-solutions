#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;
int cnt[4 * MAXN];
bool lazy[4 * MAXN];

static inline void apply(int node, int l, int r) {
    cnt[node] = (r - l + 1) - cnt[node];
    lazy[node] ^= 1;
}

static inline void push(int node, int l, int r) {
    if (lazy[node]) {
        int mid = (l + r) >> 1;
        apply(node << 1, l, mid);
        apply(node << 1 | 1, mid + 1, r);
        lazy[node] = false;
    }
}

void build(int node, int l, int r) {
    cnt[node] = r - l + 1;
    lazy[node] = false;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
}

void toggle(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        apply(node, l, r);
        return;
    }
    push(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) toggle(node << 1, l, mid, ql, qr);
    if (qr > mid) toggle(node << 1 | 1, mid + 1, r, ql, qr);
    cnt[node] = cnt[node << 1] + cnt[node << 1 | 1];
}

int kth(int node, int l, int r, int k) {
    if (l == r) return l;
    push(node, l, r);
    int mid = (l + r) >> 1;
    if (k <= cnt[node << 1]) return kth(node << 1, l, mid, k);
    return kth(node << 1 | 1, mid + 1, r, k - cnt[node << 1]);
}

static char ibuf[1 << 20];
static int ip = 0, ilen = 0;
static inline int gc() {
    if (ip == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ip = 0;
        if (!ilen) return -1;
    }
    return ibuf[ip++];
}
static inline int readInt() {
    int c = gc();
    while (c != '-' && (c < '0' || c > '9')) c = gc();
    int x = 0, neg = 0;
    if (c == '-') { neg = 1; c = gc(); }
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return neg ? -x : x;
}

static char obuf[12 * MAXN];
static int op = 0;
static inline void wstr(const char *s) {
    while (*s) obuf[op++] = *s++;
    obuf[op++] = '\n';
}
static inline void wint(int x) {
    char t[12];
    int n = 0;
    if (x == 0) t[n++] = '0';
    while (x) { t[n++] = char('0' + x % 10); x /= 10; }
    while (n) obuf[op++] = t[--n];
    obuf[op++] = '\n';
}

int main() {
    int N = readInt(), M = readInt(), L = readInt();
    build(1, 1, N);
    for (int i = 0; i < M; ++i) {
        int a = readInt(), b = readInt();
        toggle(1, 1, N, a, b);
        if (cnt[1] < L) {
            wstr("AC?");
        } else {
            wint(kth(1, 1, N, L));
        }
    }
    fwrite(obuf, 1, op, stdout);
    return 0;
}
