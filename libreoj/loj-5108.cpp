#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int n, m, d;
ll k;
struct Node {
    ll mn, mx, best, lazy;
};
vector<Node> t;

void apply(int p, ll v) {
    t[p].mn += v;
    t[p].mx += v;
    t[p].lazy += v;
}
void pushDown(int p) {
    if (t[p].lazy) {
        apply(p << 1, t[p].lazy);
        apply(p << 1 | 1, t[p].lazy);
        t[p].lazy = 0;
    }
}
void pull(int p) {
    t[p].mn = min(t[p << 1].mn, t[p << 1 | 1].mn);
    t[p].mx = max(t[p << 1].mx, t[p << 1 | 1].mx);
    t[p].best = max(max(t[p << 1].best, t[p << 1 | 1].best),
                    t[p << 1 | 1].mx - t[p << 1].mn);
}
void build(int p, int l, int r) {
    t[p].mn = t[p].mx = -k * l;
    t[p].best = 0;
    t[p].lazy = 0;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    pull(p);
}
void rangeAdd(int p, int l, int r, int ql, int qr, ll v) {
    if (ql <= l && r <= qr) { apply(p, v); return; }
    pushDown(p);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeAdd(p << 1, l, mid, ql, qr, v);
    if (qr > mid) rangeAdd(p << 1 | 1, mid + 1, r, ql, qr, v);
    pull(p);
}

int main() {
    scanf("%d %d %lld %d", &n, &m, &k, &d);
    t.assign(4 * (n + 2), {0, 0, 0, 0});
    build(1, 0, n);
    for (int i = 0; i < m; i++) {
        int r; ll x;
        scanf("%d %lld", &r, &x);
        rangeAdd(1, 0, n, r, n, x);
        if (t[1].best <= k * d) printf("TAK\n");
        else printf("NIE\n");
    }
    return 0;
}
// Time: O(m log n), Memory: O(n)
