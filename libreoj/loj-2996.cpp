#include <bits/stdc++.h>
using namespace std;

const int N = 100005;
const long long NEG = -1e18;

int n;
long long h[N], p[N], c[N], b[N];
int tot;

struct Seg {
    int l, r;
    long long mx, lazy;
} t[N * 4];

void build(int p, int l, int r) {
    t[p].l = l; t[p].r = r;
    t[p].mx = 0; t[p].lazy = 0;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
}
void spread(int p) {
    if (t[p].lazy) {
        t[p * 2].mx += t[p].lazy;
        t[p * 2].lazy += t[p].lazy;
        t[p * 2 + 1].mx += t[p].lazy;
        t[p * 2 + 1].lazy += t[p].lazy;
        t[p].lazy = 0;
    }
}
void add(int p, int l, int r, long long val) {
    if (t[p].l >= l && t[p].r <= r) {
        t[p].mx += val; t[p].lazy += val;
        return;
    }
    spread(p);
    int mid = (t[p].l + t[p].r) >> 1;
    if (l <= mid) add(p * 2, l, r, val);
    if (r > mid) add(p * 2 + 1, mid + 1, r, val);
    t[p].mx = max(t[p * 2].mx, t[p * 2 + 1].mx);
}
void reset(int p, int l, long long val) {
    if (t[p].l == t[p].r) {
        t[p].mx = max(t[p].mx, val);
        return;
    }
    spread(p);
    int mid = (t[p].l + t[p].r) >> 1;
    if (l <= mid) reset(p * 2, l, val);
    else reset(p * 2 + 1, l, val);
    t[p].mx = max(t[p * 2].mx, t[p * 2 + 1].mx);
}
long long ask(int p, int l, int r) {
    if (t[p].l >= l && t[p].r <= r) return t[p].mx;
    spread(p);
    int mid = (t[p].l + t[p].r) >> 1;
    long long res = NEG;
    if (l <= mid) res = max(res, ask(p * 2, l, r));
    if (r > mid) res = max(res, ask(p * 2 + 1, mid + 1, r));
    return res;
}

int raw(long long x) {
    return lower_bound(b + 1, b + tot + 1, x) - b;
}

int main() {
    scanf("%d", &n);
    for (int i = 1; i <= n; i++) {
        scanf("%lld%lld%lld", &h[i], &p[i], &c[i]);
        b[i] = h[i];
    }
    sort(b + 1, b + n + 1);
    tot = unique(b + 1, b + n + 1) - b - 1;

    vector<long long> lf(n + 2, 0), rf(n + 2, 0);
    build(1, 1, tot);
    reset(1, 1, 0);
    for (int i = 1; i <= n; i++) {
        int x = raw(h[i]);
        long long mx = ask(1, 1, x);
        lf[i] = mx + p[i];
        if (x > 1) add(1, 1, x - 1, -c[i]);
        reset(1, x, lf[i]);
    }
    build(1, 1, tot);
    reset(1, 1, 0);
    for (int i = n; i >= 1; i--) {
        int x = raw(h[i]);
        long long mx = ask(1, 1, x);
        rf[i] = mx + p[i];
        if (x > 1) add(1, 1, x - 1, -c[i]);
        reset(1, x, rf[i]);
    }
    long long ans = 0;
    for (int i = 1; i <= n; i++)
        ans = max(ans, lf[i] + rf[i] - p[i]);
    printf("%lld\n", ans);
    return 0;
}
// Time: O(N log N), Memory: O(N)
