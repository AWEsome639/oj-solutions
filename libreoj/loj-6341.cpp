#include <bits/stdc++.h>
using namespace std;

struct Node {
    vector<pair<int, int>> pre, suf;
    int all;
    int len;
};

const int INF = 1e9;
int K;

int cross(const Node &a, const Node &b) {
    int best = INF;
    for (size_t i = 0; i < a.suf.size(); i++) {
        int v1 = a.suf[i].first, l1 = a.suf[i].second;
        if (v1 >= K) best = min(best, l1);
        int lo = 0, hi = (int)b.pre.size() - 1, rr = -1;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if ((v1 | b.pre[mid].first) >= K) { rr = mid; hi = mid - 1; }
            else lo = mid + 1;
        }
        if (rr >= 0) best = min(best, l1 + b.pre[rr].second);
    }
    for (size_t i = 0; i < b.pre.size(); i++) {
        if (b.pre[i].first >= K) best = min(best, b.pre[i].second);
    }
    return best;
}

Node mergeNode(const Node &a, const Node &b) {
    Node c;
    c.len = a.len + b.len;
    c.all = a.all | b.all;
    c.pre = a.pre;
    for (size_t i = 0; i < b.pre.size(); i++) {
        int v = a.all | b.pre[i].first;
        int l = a.len + b.pre[i].second;
        if (c.pre.back().first != v) c.pre.push_back({v, l});
    }
    c.suf = b.suf;
    for (int i = (int)a.suf.size() - 1; i >= 0; i--) {
        int v = b.all | a.suf[i].first;
        int l = b.len + a.suf[i].second;
        if (c.suf.back().first != v) c.suf.push_back({v, l});
    }
    return c;
}

int n, q;
vector<Node> seg;
vector<int> arr;

void build(int p, int l, int r) {
    if (l == r) {
        seg[p].pre.clear(); seg[p].suf.clear();
        seg[p].pre.push_back({arr[l], 1});
        seg[p].suf.push_back({arr[l], 1});
        seg[p].all = arr[l]; seg[p].len = 1;
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    seg[p] = mergeNode(seg[p * 2], seg[p * 2 + 1]);
}

void update(int p, int l, int r, int pos, int val) {
    if (l == r) {
        arr[l] = val;
        seg[p].pre[0] = {val, 1};
        seg[p].suf[0] = {val, 1};
        seg[p].all = val;
        return;
    }
    int mid = (l + r) / 2;
    if (pos <= mid) update(p * 2, l, mid, pos, val);
    else update(p * 2 + 1, mid + 1, r, pos, val);
    seg[p] = mergeNode(seg[p * 2], seg[p * 2 + 1]);
}

pair<Node, int> query(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) {
        int b = INF;
        for (size_t i = 0; i < seg[p].suf.size(); i++)
            if (seg[p].suf[i].first >= K) b = min(b, seg[p].suf[i].second);
        for (size_t i = 0; i < seg[p].pre.size(); i++)
            if (seg[p].pre[i].first >= K) b = min(b, seg[p].pre[i].second);
        return {seg[p], b};
    }
    int mid = (l + r) / 2;
    if (qr <= mid) return query(p * 2, l, mid, ql, qr);
    if (ql > mid) return query(p * 2 + 1, mid + 1, r, ql, qr);
    auto L = query(p * 2, l, mid, ql, qr);
    auto R = query(p * 2 + 1, mid + 1, r, ql, qr);
    int b = min(L.second, R.second);
    b = min(b, cross(L.first, R.first));
    return {mergeNode(L.first, R.first), b};
}

int main() {
    scanf("%d %d", &n, &q);
    arr.resize(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &arr[i]);
    seg.resize(4 * n + 5);
    build(1, 1, n);
    while (q--) {
        int op;
        scanf("%d", &op);
        if (op == 1) {
            int i, x;
            scanf("%d %d", &i, &x);
            update(1, 1, n, i, x);
        } else {
            scanf("%d", &K);
            auto res = query(1, 1, n, 1, n);
            int best = res.second;
            printf("%d\n", best >= INF ? -1 : best);
        }
    }
    return 0;
}
// Time: O((n+q) log n * 30^2), Memory: O(n log n * 30)
