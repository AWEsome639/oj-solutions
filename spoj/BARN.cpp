#include <cstdio>
#include <algorithm>
#include <vector>

struct SegTree {
    int n;
    std::vector<long long> mn, lz;
    explicit SegTree(int n_) : n(n_), mn(4 * n_ + 8), lz(4 * n_ + 8, 0) {}
    void build(int p, int l, int r, const int *c) {
        if (l == r) { mn[p] = c[l]; return; }
        int m = (l + r) >> 1;
        build(p << 1, l, m, c);
        build(p << 1 | 1, m + 1, r, c);
        mn[p] = std::min(mn[p << 1], mn[p << 1 | 1]);
    }
    void apply(int p, long long v) { mn[p] += v; lz[p] += v; }
    void push(int p) { if (lz[p]) { apply(p << 1, lz[p]); apply(p << 1 | 1, lz[p]); lz[p] = 0; } }
    void add(int p, int l, int r, int ql, int qr, long long v) {
        if (ql <= l && r <= qr) { apply(p, v); return; }
        push(p);
        int m = (l + r) >> 1;
        if (ql <= m) add(p << 1, l, m, ql, qr, v);
        if (qr > m) add(p << 1 | 1, m + 1, r, ql, qr, v);
        mn[p] = std::min(mn[p << 1], mn[p << 1 | 1]);
    }
    long long qmin(int p, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return mn[p];
        push(p);
        int m = (l + r) >> 1;
        long long res = (long long)4e18;
        if (ql <= m) res = std::min(res, qmin(p << 1, l, m, ql, qr));
        if (qr > m) res = std::min(res, qmin(p << 1 | 1, m + 1, r, ql, qr));
        return res;
    }
};

struct Itv { int a, b; };

static bool cmpB(const Itv &x, const Itv &y) { return x.b != y.b ? x.b < y.b : x.a < y.a; }

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    std::vector<int> c(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &c[i]);
    std::vector<Itv> v(m);
    for (int i = 0; i < m; i++) scanf("%d %d", &v[i].a, &v[i].b);
    std::sort(v.begin(), v.end(), cmpB);
    SegTree st(n);
    st.build(1, 1, n, c.data());
    int cnt = 0;
    for (int i = 0; i < m; i++) {
        if (st.qmin(1, 1, n, v[i].a, v[i].b) >= 1) {
            st.add(1, 1, n, v[i].a, v[i].b, -1);
            cnt++;
        }
    }
    printf("%d\n", cnt);
    return 0;
}
