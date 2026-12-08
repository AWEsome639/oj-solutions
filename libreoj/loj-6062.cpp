// LOJ 6062 「2017 山东一轮集训 Day2」Pair
// 一个长度 m 的窗口能与 b 两两配对(和 >= h) 当且仅当把窗口升序排成 a_(1..m)、
// b 升序为 b_(1..m) 后，a_(i) + b_(m+1-i) >= h 对所有 i 成立。
// 令 need_i = h - b_(m+1-i)（随 i 单调不减），条件等价于 a_(i) >= need_i
// ⇔ 对每个 i，窗口内 >= need_i 的元素个数 >= m-i+1。
// 线段树维护 g_i = #{窗口元素 >= need_i} - (m-i+1)，加入/删除元素 x 即对
// 前缀 [1, cnt(need <= x)] 整体 +1/-1；全部 g_i >= 0 即 min >= 0。滑动窗口 O(n log m)。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static char ibuf[1 << 25];
static size_t ipos = 0, ilen = 0;
static inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return ibuf[ipos++];
}
static inline bool readInt(ll &out) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    ll v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    out = neg ? -v : v;
    return true;
}

struct SegTree {
    int n;
    vector<ll> mn, lz;
    void init(int n_) {
        n = n_;
        mn.assign(4 * n + 4, 0);
        lz.assign(4 * n + 4, 0);
        build(1, 1, n);
    }
    // 叶子 i 的初始值 = -(m - i + 1) = i - (m+1)
    void build(int o, int l, int r) {
        if (l == r) { mn[o] = (ll)l - (n + 1); return; }
        int mid = (l + r) >> 1;
        build(o << 1, l, mid);
        build(o << 1 | 1, mid + 1, r);
        mn[o] = min(mn[o << 1], mn[o << 1 | 1]);
    }
    inline void apply(int o, ll v) { mn[o] += v; lz[o] += v; }
    inline void push(int o) {
        if (lz[o]) { apply(o << 1, lz[o]); apply(o << 1 | 1, lz[o]); lz[o] = 0; }
    }
    void add(int o, int l, int r, int ql, int qr, ll v) {
        if (ql > r || qr < l) return;
        if (ql <= l && r <= qr) { apply(o, v); return; }
        push(o);
        int mid = (l + r) >> 1;
        add(o << 1, l, mid, ql, qr, v);
        add(o << 1 | 1, mid + 1, r, ql, qr, v);
        mn[o] = min(mn[o << 1], mn[o << 1 | 1]);
    }
    void add(int l, int r, ll v) { if (l <= r) add(1, 1, n, l, r, v); }
    ll minAll() const { return mn[1]; }
};

int main() {
    ll n, m, h;
    if (!readInt(n) || !readInt(m) || !readInt(h)) return 0;
    vector<ll> b(m), a(n);
    for (ll i = 0; i < m; i++) readInt(b[i]);
    for (ll i = 0; i < n; i++) readInt(a[i]);
    sort(b.begin(), b.end());  // 升序
    vector<ll> need(m);        // need[i] 对应 i+1（1-indexed），单调不减
    for (int i = 0; i < (int)m; i++) need[i] = h - b[m - 1 - i];
    SegTree st;
    st.init((int)m);
    auto pos = [&](ll x) -> int {  // need 中 <= x 的个数 = 影响的前缀长度
        return (int)(upper_bound(need.begin(), need.end(), x) - need.begin());
    };
    long long ans = 0;
    for (ll r = 1; r <= n; r++) {
        st.add(1, pos(a[r - 1]), 1);
        if (r > m) st.add(1, pos(a[r - m - 1]), -1);
        if (r >= m && st.minAll() >= 0) ans++;
    }
    printf("%lld\n", ans);
    return 0;
}
