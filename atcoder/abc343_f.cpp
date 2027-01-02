#include <bits/stdc++.h>
using namespace std;

// ABC343 F - Second Largest Query
// Segment tree over (largest value, count, second largest value, count).

typedef long long ll;

struct Node {
    ll m1, m2;
    int c1, c2;
};

Node mergeNode(const Node &a, const Node &b) {
    if (a.c1 == 0) return b;
    if (b.c1 == 0) return a;
    ll vals[4] = {a.m1, a.m2, b.m1, b.m2};
    int cnts[4] = {a.c1, a.c2, b.c1, b.c2};
    ll best = LLONG_MIN, sec = LLONG_MIN;
    for (int i = 0; i < 4; i++) {
        if (cnts[i] == 0) continue;
        if (vals[i] > best) { sec = best; best = vals[i]; }
        else if (vals[i] > sec && vals[i] != best) { sec = vals[i]; }
    }
    Node r;
    r.m1 = best; r.c1 = 0; r.m2 = sec; r.c2 = 0;
    for (int i = 0; i < 4; i++) {
        if (cnts[i] == 0) continue;
        if (vals[i] == best) r.c1 += cnts[i];
        else if (vals[i] == sec) r.c2 += cnts[i];
    }
    return r;
}

int n;
vector<Node> seg;

void build(vector<ll> &a) {
    int sz = 1;
    while (sz < n) sz <<= 1;
    Node empty;
    empty.m1 = LLONG_MIN; empty.m2 = LLONG_MIN; empty.c1 = 0; empty.c2 = 0;
    seg.assign(2 * sz, empty);
    for (int i = 0; i < n; i++) {
        seg[sz + i].m1 = a[i]; seg[sz + i].c1 = 1;
        seg[sz + i].m2 = LLONG_MIN; seg[sz + i].c2 = 0;
    }
    for (int i = sz - 1; i >= 1; i--) seg[i] = mergeNode(seg[2 * i], seg[2 * i + 1]);
}

void update(int pos, ll val) {
    int sz = (int)seg.size() / 2;
    int x = sz + pos;
    seg[x].m1 = val; seg[x].c1 = 1; seg[x].m2 = LLONG_MIN; seg[x].c2 = 0;
    x >>= 1;
    while (x >= 1) {
        seg[x] = mergeNode(seg[2 * x], seg[2 * x + 1]);
        x >>= 1;
    }
}

Node query(int l, int r) {  // [l, r]
    int sz = (int)seg.size() / 2;
    Node left, right;
    left.c1 = right.c1 = 0;
    left.m1 = right.m1 = LLONG_MIN; left.m2 = right.m2 = LLONG_MIN;
    left.c2 = right.c2 = 0;
    l += sz; r += sz + 1;
    while (l < r) {
        if (l & 1) { left = mergeNode(left, seg[l]); l++; }
        if (r & 1) { r--; right = mergeNode(seg[r], right); }
        l >>= 1; r >>= 1;
    }
    return mergeNode(left, right);
}

int main() {
    int Q;
    if (scanf("%d %d", &n, &Q) != 2) return 0;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) scanf("%lld", &a[i]);
    build(a);
    while (Q--) {
        int t;
        scanf("%d", &t);
        if (t == 1) {
            int p; ll x;
            scanf("%d %lld", &p, &x);
            update(p - 1, x);
        } else {
            int l, r;
            scanf("%d %d", &l, &r);
            Node res = query(l - 1, r - 1);
            printf("%d\n", res.c2);
        }
    }
    return 0;
}
