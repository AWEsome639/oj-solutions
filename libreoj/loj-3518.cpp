#include <bits/stdc++.h>
using namespace std;

const int MAXN = 1000005;

int n, K, q;
int a[MAXN];
pair<int, int> seg[4 * MAXN];

void build(int k, int l, int r) {
    if (l == r) { seg[k] = make_pair(a[l], l); return; }
    int mid = (l + r) >> 1;
    build(k << 1, l, mid);
    build(k << 1 | 1, mid + 1, r);
    seg[k] = max(seg[k << 1], seg[k << 1 | 1]);
}

void update(int k, int l, int r, int x, int v) {
    if (l == r) { seg[k] = make_pair(v, l); return; }
    int mid = (l + r) >> 1;
    if (x <= mid) update(k << 1, l, mid, x, v);
    else update(k << 1 | 1, mid + 1, r, x, v);
    seg[k] = max(seg[k << 1], seg[k << 1 | 1]);
}

pair<int, int> query(int k, int l, int r, int ql, int qr) {
    if (ql > r || qr < l) return make_pair(-1, 0);
    if (ql <= l && r <= qr) return seg[k];
    int mid = (l + r) >> 1;
    return max(query(k << 1, l, mid, ql, qr),
               query(k << 1 | 1, mid + 1, r, ql, qr));
}

int blockL(int i) { return (i - 1) * K + 1; }
int blockR(int i) { return min(i * K, n); }

int gv(int x) {
    int lv = -1, rv = -1;
    int l1 = max(1, x - K + 1), r1 = x - 1;
    if (l1 <= r1) lv = query(1, 1, n, l1, r1).first;
    int l2 = x + 1, r2 = min(n, x + K - 1);
    if (l2 <= r2) rv = query(1, 1, n, l2, r2).first;
    return a[x] + max(lv, rv);
}

int main() {
    scanf("%d %d %d", &n, &K, &q);
    for (int i = 1; i <= n; ++i) scanf("%d", &a[i]);
    build(1, 1, n);

    int B = (n + K - 1) / K;
    vector<int> v1(B + 2, 0);
    multiset<int> S;
    for (int i = 1; i <= B; ++i) {
        int rep = query(1, 1, n, blockL(i), blockR(i)).second;
        v1[i] = gv(rep);
        S.insert(v1[i]);
    }
    printf("%d\n", *S.rbegin());

    while (q--) {
        int x, y;
        scanf("%d %d", &x, &y);
        a[x] = y;
        update(1, 1, n, x, y);
        int t = (x - 1) / K + 1;
        for (int d = -1; d <= 1; ++d) {
            int i = t + d;
            if (i < 1 || i > B) continue;
            S.erase(S.find(v1[i]));
            int rep = query(1, 1, n, blockL(i), blockR(i)).second;
            v1[i] = gv(rep);
            S.insert(v1[i]);
        }
        printf("%d\n", *S.rbegin());
    }
    return 0;
}
// Time: O((n+q) log n), Memory: O(n)
