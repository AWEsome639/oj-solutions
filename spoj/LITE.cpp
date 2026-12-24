#include <bits/stdc++.h>
using namespace std;
static vector<int> tree, lazy;
static void applyFlip(int node, int len) {
    tree[node] = len - tree[node];
    lazy[node] ^= 1;
}
static void pushDown(int node, int l, int r) {
    if (!lazy[node] || l == r) return;
    int mid = (l + r) >> 1;
    applyFlip(node << 1, mid - l + 1);
    applyFlip(node << 1 | 1, r - mid);
    lazy[node] = 0;
}
static void update(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) { applyFlip(node, r - l + 1); return; }
    pushDown(node, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(node << 1, l, mid, ql, qr);
    if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr);
    tree[node] = tree[node << 1] + tree[node << 1 | 1];
}
static int query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return tree[node];
    pushDown(node, l, r);
    int mid = (l + r) >> 1, res = 0;
    if (ql <= mid) res += query(node << 1, l, mid, ql, qr);
    if (qr > mid) res += query(node << 1 | 1, mid + 1, r, ql, qr);
    return res;
}
int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    tree.assign(4 * N + 5, 0);
    lazy.assign(4 * N + 5, 0);
    string out;
    for (int i = 0; i < M; ++i) {
        int op, s, e;
        scanf("%d %d %d", &op, &s, &e);
        if (op == 0) update(1, 1, N, s, e);
        else { out += to_string(query(1, 1, N, s, e)); out.push_back('\n'); }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
