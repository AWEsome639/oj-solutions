#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 500005;
static const int SZ = MAXN * 4;
int n, m;
int A[MAXN];

struct Node { int mn, bandv, borv, tagAnd, tagOr; };
Node tr[SZ];

inline void applyAnd(int p, int x) {
    tr[p].mn &= x;
    tr[p].bandv &= x;
    tr[p].borv &= x;
    tr[p].tagAnd &= x;
    tr[p].tagOr &= x;
}
inline void applyOr(int p, int x) {
    tr[p].mn |= x;
    tr[p].bandv |= x;
    tr[p].borv |= x;
    tr[p].tagOr |= x;
}
inline void pushDown(int p) {
    if (tr[p].tagAnd != INT_MAX) {
        applyAnd(p << 1, tr[p].tagAnd);
        applyAnd(p << 1 | 1, tr[p].tagAnd);
        tr[p].tagAnd = INT_MAX;
    }
    if (tr[p].tagOr != 0) {
        applyOr(p << 1, tr[p].tagOr);
        applyOr(p << 1 | 1, tr[p].tagOr);
        tr[p].tagOr = 0;
    }
}
inline void pushUp(int p) {
    tr[p].mn = min(tr[p << 1].mn, tr[p << 1 | 1].mn);
    tr[p].bandv = tr[p << 1].bandv & tr[p << 1 | 1].bandv;
    tr[p].borv = tr[p << 1].borv | tr[p << 1 | 1].borv;
}
void build(int p, int l, int r) {
    tr[p].tagAnd = INT_MAX;
    tr[p].tagOr = 0;
    if (l == r) {
        tr[p].mn = tr[p].bandv = tr[p].borv = A[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    pushUp(p);
}
void updAnd(int p, int l, int r, int ql, int qr, int x) {
    if (ql <= l && r <= qr) {
        if ((tr[p].borv & ~x) == 0) return;
        if (((tr[p].borv ^ tr[p].bandv) & ~x) == 0) {
            applyAnd(p, x);
            return;
        }
    }
    if (l == r) { applyAnd(p, x); return; }
    pushDown(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) updAnd(p << 1, l, mid, ql, qr, x);
    if (qr > mid) updAnd(p << 1 | 1, mid + 1, r, ql, qr, x);
    pushUp(p);
}
void updOr(int p, int l, int r, int ql, int qr, int x) {
    if (ql <= l && r <= qr) {
        if ((tr[p].bandv & x) == x) return;
        if (((tr[p].borv ^ tr[p].bandv) & x) == 0) {
            applyOr(p, x);
            return;
        }
    }
    if (l == r) { applyOr(p, x); return; }
    pushDown(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) updOr(p << 1, l, mid, ql, qr, x);
    if (qr > mid) updOr(p << 1 | 1, mid + 1, r, ql, qr, x);
    pushUp(p);
}
int queryMin(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tr[p].mn;
    pushDown(p);
    int mid = (l + r) >> 1;
    int ans = INT_MAX;
    if (ql <= mid) ans = min(ans, queryMin(p << 1, l, mid, ql, qr));
    if (qr > mid) ans = min(ans, queryMin(p << 1 | 1, mid + 1, r, ql, qr));
    return ans;
}

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
inline int readInt() {
    int c;
    do {
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) return 0; }
        c = ibuf[ipos++];
    } while (c <= ' ');
    int sign = 1;
    if (c == '-') { sign = -1; c = ibuf[ipos++]; }
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin); ipos = 0; if (ilen <= 0) break; }
        c = ibuf[ipos++];
    }
    return v * sign;
}

int main() {
    n = readInt(); m = readInt();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; ++i) A[i] = readInt();
    build(1, 1, n);
    string out;
    out.reserve(16 * 1024 * 1024);
    char tmp[16];
    while (m--) {
        int op = readInt(), l = readInt(), r = readInt();
        if (op == 1) {
            int x = readInt();
            updAnd(1, 1, n, l, r, x);
        } else if (op == 2) {
            int x = readInt();
            updOr(1, 1, n, l, r, x);
        } else {
            int ans = queryMin(1, 1, n, l, r);
            int len = snprintf(tmp, sizeof(tmp), "%d\n", ans);
            out.append(tmp, len);
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
// Time: O((n+m) log n log V), Memory: O(n)
