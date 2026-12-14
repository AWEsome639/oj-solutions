#include <bits/stdc++.h>
using namespace std;

const int MAXN = 500005;

int N, Q, Cc;
int arr[MAXN];
int lc[4 * MAXN], rc[4 * MAXN], cnt[4 * MAXN], tag[4 * MAXN];

struct Node { int lc, rc, cnt; };

void apply(int x, int c) {
    lc[x] = rc[x] = c;
    cnt[x] = 1;
    tag[x] = c;
}

void pull(int x) {
    lc[x] = lc[x << 1];
    rc[x] = rc[x << 1 | 1];
    cnt[x] = cnt[x << 1] + cnt[x << 1 | 1] - (rc[x << 1] == lc[x << 1 | 1]);
}

void push(int x) {
    if (tag[x] != -1) {
        apply(x << 1, tag[x]);
        apply(x << 1 | 1, tag[x]);
        tag[x] = -1;
    }
}

void build(int x, int l, int r) {
    tag[x] = -1;
    if (l == r) { apply(x, arr[l]); return; }
    int mid = (l + r) >> 1;
    build(x << 1, l, mid);
    build(x << 1 | 1, mid + 1, r);
    pull(x);
}

void update(int x, int l, int r, int ql, int qr, int c) {
    if (ql <= l && r <= qr) { apply(x, c); return; }
    push(x);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(x << 1, l, mid, ql, qr, c);
    if (qr > mid) update(x << 1 | 1, mid + 1, r, ql, qr, c);
    pull(x);
}

Node query(int x, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return (Node){lc[x], rc[x], cnt[x]};
    push(x);
    int mid = (l + r) >> 1;
    if (qr <= mid) return query(x << 1, l, mid, ql, qr);
    if (ql > mid) return query(x << 1 | 1, mid + 1, r, ql, qr);
    Node a = query(x << 1, l, mid, ql, qr);
    Node b = query(x << 1 | 1, mid + 1, r, ql, qr);
    Node res;
    res.lc = a.lc; res.rc = b.rc;
    res.cnt = a.cnt + b.cnt - (a.rc == b.lc);
    return res;
}

int off = 0;
bool rev = false;

int toPhys(int p) {
    int p0 = p - 1;
    int q = rev ? (off - p0 + N) % N : (p0 + off) % N;
    return q + 1;
}

void paintLogical(int l, int r, int c) {
    if (l <= r) {
        int ql = toPhys(l), qr = toPhys(r);
        if (ql > qr) swap(ql, qr);
        update(1, 1, N, ql, qr, c);
    } else {
        int ql = toPhys(l), qr = toPhys(N);
        if (ql > qr) swap(ql, qr);
        update(1, 1, N, ql, qr, c);
        ql = toPhys(1); qr = toPhys(r);
        if (ql > qr) swap(ql, qr);
        update(1, 1, N, ql, qr, c);
    }
}

Node queryLogical(int l, int r) {
    if (l <= r) {
        int ql = toPhys(l), qr = toPhys(r);
        if (ql > qr) swap(ql, qr);
        return query(1, 1, N, ql, qr);
    }
    Node a = query(1, 1, N, min(toPhys(l), toPhys(N)), max(toPhys(l), toPhys(N)));
    Node b = query(1, 1, N, min(toPhys(1), toPhys(r)), max(toPhys(1), toPhys(r)));
    Node res;
    res.lc = a.lc; res.rc = b.rc;
    res.cnt = a.cnt + b.cnt - (a.rc == b.lc);
    return res;
}

int main() {
    scanf("%d %d", &N, &Cc);
    for (int i = 1; i <= N; i++) scanf("%d", &arr[i]);
    scanf("%d", &Q);
    build(1, 1, N);
    while (Q--) {
        char op[8];
        scanf("%s", op);
        if (op[0] == 'C' && op[1] == 0) {
            int ans = cnt[1] - (lc[1] == rc[1] ? 1 : 0);
            printf("%d\n", ans);
        } else if (op[0] == 'R') {
            int k; scanf("%d", &k);
            off = (off - k % N + N) % N;
        } else if (op[0] == 'F') {
            rev = !rev;
        } else if (op[0] == 'S') {
            int i, j; scanf("%d %d", &i, &j);
            int ci = query(1, 1, N, toPhys(i), toPhys(i)).lc;
            int cj = query(1, 1, N, toPhys(j), toPhys(j)).lc;
            paintLogical(i, i, cj);
            paintLogical(j, j, ci);
        } else if (op[0] == 'P') {
            int i, j, x; scanf("%d %d %d", &i, &j, &x);
            paintLogical(i, j, x);
        } else if (op[0] == 'C' && op[1] == 'S') {
            int i, j; scanf("%d %d", &i, &j);
            Node nd = queryLogical(i, j);
            printf("%d\n", nd.cnt);
        }
    }
    return 0;
}
// Time: O((N+Q) log N), Memory: O(N)
