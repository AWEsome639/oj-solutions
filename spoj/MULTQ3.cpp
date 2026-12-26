#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static int cnt3[4 * MAXN][3];
static unsigned char lazy_[4 * MAXN];

static void build(int node, int l, int r) {
    cnt3[node][0] = r - l + 1;
    cnt3[node][1] = cnt3[node][2] = 0;
    lazy_[node] = 0;
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
}
static void rotateOne(int node) {
    int t = cnt3[node][2];
    cnt3[node][2] = cnt3[node][1];
    cnt3[node][1] = cnt3[node][0];
    cnt3[node][0] = t;
}
static void applyShift(int node, int s) {
    s %= 3;
    for (int i = 0; i < s; i++) rotateOne(node);
    lazy_[node] = (unsigned char)((lazy_[node] + s) % 3);
}
static void pushDown(int node) {
    if (lazy_[node]) {
        applyShift(node << 1, lazy_[node]);
        applyShift(node << 1 | 1, lazy_[node]);
        lazy_[node] = 0;
    }
}
static void update(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) { applyShift(node, 1); return; }
    pushDown(node);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(node << 1, l, mid, ql, qr);
    if (qr > mid) update(node << 1 | 1, mid + 1, r, ql, qr);
    cnt3[node][0] = cnt3[node << 1][0] + cnt3[node << 1 | 1][0];
    cnt3[node][1] = cnt3[node << 1][1] + cnt3[node << 1 | 1][1];
    cnt3[node][2] = cnt3[node << 1][2] + cnt3[node << 1 | 1][2];
}
static int query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return cnt3[node][0];
    pushDown(node);
    int mid = (l + r) >> 1;
    int res = 0;
    if (ql <= mid) res += query(node << 1, l, mid, ql, qr);
    if (qr > mid) res += query(node << 1 | 1, mid + 1, r, ql, qr);
    return res;
}

int main() {
    int N, Q;
    if (scanf("%d %d", &N, &Q) != 2) return 0;
    build(1, 0, N - 1);
    string out;
    out.reserve(1 << 20);
    for (int i = 0; i < Q; i++) {
        int type, A, B;
        scanf("%d %d %d", &type, &A, &B);
        if (type == 0) update(1, 0, N - 1, A, B);
        else {
            out += to_string(query(1, 0, N - 1, A, B));
            out.push_back('\n');
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
