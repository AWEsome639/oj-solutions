#include <bits/stdc++.h>
using namespace std;

// Persistent Segment Tree for point update and point query
// All indices are 1-based

const int MAXN = 1000000 + 10;
const int MAXM = 1000000 + 10;
const int MAXNODE = MAXN * 23; // Enough for all versions and updates

struct Node {
    int l, r;
    int val;
} seg[MAXNODE];

int root[MAXM]; // root[i]: root of version i
int tot = 0;    // total nodes used

// Build initial segment tree
int build(int l, int r, const vector<int>& a) {
    int now = ++tot;
    if (l == r) {
        seg[now].val = a[l-1];
        return now;
    }
    int m = (l + r) >> 1;
    seg[now].l = build(l, m, a);
    seg[now].r = build(m+1, r, a);
    return now;
}

// Update position pos to val, based on previous version prev, return new root
int update(int prev, int l, int r, int pos, int val) {
    int now = ++tot;
    seg[now] = seg[prev];
    if (l == r) {
        seg[now].val = val;
        return now;
    }
    int m = (l + r) >> 1;
    if (pos <= m)
        seg[now].l = update(seg[prev].l, l, m, pos, val);
    else
        seg[now].r = update(seg[prev].r, m+1, r, pos, val);
    return now;
}

// Query position pos in version root
int query(int now, int l, int r, int pos) {
    if (l == r) return seg[now].val;
    int m = (l + r) >> 1;
    if (pos <= m)
        return query(seg[now].l, l, m, pos);
    else
        return query(seg[now].r, m+1, r, pos);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) cin >> a[i];

    // Build version 0
    root[0] = build(1, N, a);

    int op_cnt = 0; // Number of operations done, version number = op_cnt
    for (int i = 1; i <= M; ++i) {
        int v, t, p, c;
        cin >> v >> t >> p;
        if (t == 1) {
            // Modify: v 1 p c
            cin >> c;
            // Create new version based on version v, modify p to c
            root[i] = update(root[v], 1, N, p, c);
        } else {
            // Query: v 2 p
            int res = query(root[v], 1, N, p);
            cout << res << '\n';
            // New version is just a copy of version v
            root[i] = root[v];
        }
    }
    return 0;
}
