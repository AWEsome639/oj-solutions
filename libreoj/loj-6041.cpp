#include <bits/stdc++.h>
// 6041: for each interval of prefix endpoints, find the longest common suffix
// of two prefixes ending in the interval.
// Reverse the string: a common suffix of prefixes equals an LCP of two
// suffixes in the reversed string. Build the suffix array, height array and an
// RMQ sparse table. Persistent segment trees over SA rank, version p contains
// the suffixes whose reversed position is <= p. For a position interval we
// query the difference of two versions and keep, per segment, the leftmost /
// rightmost present rank and the best LCP between adjacent present ranks.
using namespace std;

/* Apple clang 没有 __lg（GCC 内建），本地补一个 */
static inline int __lg(unsigned x){ int r=0; while(x>>=1) ++r; return r; }

int n, m;
string s;

vector<int> sa, rk, height;
vector<vector<int>> st; // sparse table on height

int rmq(int l, int r) { // min height on ranks (l..r], i.e. h[l+1..r]
    if (l >= r) return 0;
    l++;
    int k = __lg(r - l + 1);
    return min(st[k][l], st[k][r - (1 << k) + 1]);
}

// persistent segment tree
struct Node {
    int lc, rc;
    int cnt;
    int mn, mx;
    int best;
};
vector<Node> tr;
int newNode() { tr.push_back({0,0,0,0,0,0}); return (int)tr.size()-1; }

struct Stats { int cnt, mn, mx, best; };

Stats mergeStats(const Stats& a, const Stats& b) {
    if (a.cnt == 0) return b;
    if (b.cnt == 0) return a;
    Stats r;
    r.cnt = a.cnt + b.cnt;
    r.mn = a.mn; r.mx = b.mx;
    r.best = max(a.best, b.best);
    r.best = max(r.best, rmq(a.mx, b.mn));
    return r;
}

int update(int prev, int l, int r, int pos) {
    int cur = newNode();
    tr[cur] = tr[prev];
    tr[cur].cnt++;
    if (l == r) {
        tr[cur].mn = tr[cur].mx = l;
        tr[cur].best = 0;
        return cur;
    }
    int mid = (l + r) / 2;
    if (pos <= mid) {
        int c = update(tr[prev].lc, l, mid, pos);
        tr[cur].lc = c;
    } else {
        int c = update(tr[prev].rc, mid + 1, r, pos);
        tr[cur].rc = c;
    }
    Stats a{tr[tr[cur].lc].cnt, tr[tr[cur].lc].mn, tr[tr[cur].lc].mx, tr[tr[cur].lc].best};
    Stats b{tr[tr[cur].rc].cnt, tr[tr[cur].rc].mn, tr[tr[cur].rc].mx, tr[tr[cur].rc].best};
    Stats m = mergeStats(a, b);
    tr[cur].cnt = m.cnt; tr[cur].mn = m.mn; tr[cur].mx = m.mx; tr[cur].best = m.best;
    return cur;
}

Stats query(int u, int v, int l, int r) {
    // effective = version u minus version v
    int cnt = tr[u].cnt - tr[v].cnt;
    if (cnt == 0) return {0,0,0,0};
    if (l == r) return {cnt, l, l, 0};
    int mid = (l + r) / 2;
    Stats a = query(tr[u].lc, tr[v].lc, l, mid);
    Stats b = query(tr[u].rc, tr[v].rc, mid + 1, r);
    return mergeStats(a, b);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> s;
    // reverse: t position p corresponds to original endpoint n-p+1
    string t(s.rbegin(), s.rend());

    sa.resize(n + 1); rk.resize(n + 1);
    vector<int> tmp(n + 1);
    for (int i = 1; i <= n; i++) { sa[i] = i; rk[i] = t[i - 1] - '0' + 1; }

    for (int k = 1; k < n; k <<= 1) {
        auto cmp = [&](int a, int b) {
            if (rk[a] != rk[b]) return rk[a] < rk[b];
            int ra = a + k <= n ? rk[a + k] : 0;
            int rb = b + k <= n ? rk[b + k] : 0;
            return ra < rb;
        };
        sort(sa.begin() + 1, sa.end(), cmp);
        tmp[sa[1]] = 1;
        for (int i = 2; i <= n; i++)
            tmp[sa[i]] = tmp[sa[i - 1]] + (cmp(sa[i - 1], sa[i]) ? 1 : 0);
        rk = tmp;
        if (rk[sa[n]] == n) break;
    }

    height.assign(n + 1, 0);
    int h = 0;
    for (int i = 1; i <= n; i++) {
        if (rk[i] == 1) { h = 0; continue; }
        int j = sa[rk[i] - 1];
        while (i + h <= n && j + h <= n && t[i + h - 1] == t[j + h - 1]) h++;
        height[rk[i]] = h;
        if (h) h--;
    }

    int LOG = __lg(n) + 1;
    st.assign(LOG + 1, vector<int>(n + 1, 0));
    for (int i = 1; i <= n; i++) st[0][i] = height[i];
    for (int k = 1; k <= LOG; k++)
        for (int i = 1; i + (1 << k) - 1 <= n; i++)
            st[k][i] = min(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);

    tr.reserve((n + 1) * 20);
    tr.push_back({0,0,0,0,0,0}); // null node
    vector<int> ver(n + 1, 0);
    for (int p = 1; p <= n; p++) {
        ver[p] = update(ver[p - 1], 1, n, rk[p]);
    }

    while (m--) {
        int l, r;
        cin >> l >> r;
        int L = n - r + 1, R = n - l + 1; // reversed position interval
        Stats res = query(ver[R], ver[L - 1], 1, n);
        cout << res.best << "\n";
    }
    return 0;
}
