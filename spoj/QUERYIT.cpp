// QUERYIT - SLIS: binary array, range flip 0<->1, longest non-decreasing subsequence.
// Node: c0 = count of 0, c1 = count of 1, inc = LIS (0*1*), dec = LDS (1*0*).
// On flip: swap(c0,c1), swap(inc,dec).
#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;

const int MAXN = 100005;

struct Node {
    int c0, c1, inc, dec;
};

Node tree[4 * MAXN];
bool lazy[4 * MAXN];
char arr[MAXN];

void pull(int v) {
    Node &L = tree[v << 1], &R = tree[v << 1 | 1];
    tree[v].c0 = L.c0 + R.c0;
    tree[v].c1 = L.c1 + R.c1;
    tree[v].inc = max(L.inc, R.inc);
    tree[v].inc = max(tree[v].inc, L.c0 + R.c1);
    tree[v].inc = max(tree[v].inc, L.c0 + R.inc);
    tree[v].inc = max(tree[v].inc, L.inc + R.c1);
    tree[v].dec = max(L.dec, R.dec);
    tree[v].dec = max(tree[v].dec, L.c1 + R.c0);
    tree[v].dec = max(tree[v].dec, L.c1 + R.dec);
    tree[v].dec = max(tree[v].dec, L.dec + R.c0);
}

void applyFlip(int v) {
    swap(tree[v].c0, tree[v].c1);
    swap(tree[v].inc, tree[v].dec);
    lazy[v] = !lazy[v];
}

void push(int v) {
    if (lazy[v]) {
        applyFlip(v << 1);
        applyFlip(v << 1 | 1);
        lazy[v] = false;
    }
}

void build(int v, int l, int r) {
    lazy[v] = false;
    if (l == r) {
        if (arr[l] == '0') {
            tree[v].c0 = 1; tree[v].c1 = 0;
        } else {
            tree[v].c0 = 0; tree[v].c1 = 1;
        }
        tree[v].inc = tree[v].dec = 1;
        return;
    }
    int m = (l + r) >> 1;
    build(v << 1, l, m);
    build(v << 1 | 1, m + 1, r);
    pull(v);
}

void flip(int v, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        applyFlip(v);
        return;
    }
    push(v);
    int m = (l + r) >> 1;
    if (ql <= m) flip(v << 1, l, m, ql, qr);
    if (qr > m) flip(v << 1 | 1, m + 1, r, ql, qr);
    pull(v);
}

int main() {
    int n, q;
    if (scanf("%d %d", &n, &q) != 2) return 0;
    scanf("%s", arr + 1);
    build(1, 1, n);
    while (q--) {
        int t;
        scanf("%d", &t);
        if (t == 0) {
            int l, r;
            scanf("%d %d", &l, &r);
            flip(1, 1, n, l, r);
        } else {
            printf("%d\n", tree[1].inc);
        }
    }
    return 0;
}
