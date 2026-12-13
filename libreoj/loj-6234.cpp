#include <bits/stdc++.h>
using namespace std;

int n;
vector<long long> mx, tag;

void push(int o) {
    if (tag[o] != 0) {
        mx[o << 1] += tag[o];
        tag[o << 1] += tag[o];
        mx[o << 1 | 1] += tag[o];
        tag[o << 1 | 1] += tag[o];
        tag[o] = 0;
    }
}

void add(int o, int l, int r, int ql, int qr, long long v) {
    if (ql <= l && r <= qr) { mx[o] += v; tag[o] += v; return; }
    push(o);
    int mid = (l + r) >> 1;
    if (ql <= mid) add(o << 1, l, mid, ql, qr, v);
    if (qr > mid) add(o << 1 | 1, mid + 1, r, ql, qr, v);
    mx[o] = max(mx[o << 1], mx[o << 1 | 1]);
}

int main() {
    scanf("%d", &n);
    vector<int> c(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &c[i]);
    mx.assign(4 * n + 5, 0);
    tag.assign(4 * n + 5, 0);
    vector<int> last1(n + 2, 0), last2(n + 2, 0);
    long long ans = 0;
    for (int i = 1; i <= n; i++) {
        int col = c[i];
        int p = last1[col], q = last2[col];
        if (p + 1 <= i) add(1, 1, n, p + 1, i, 1);
        if (q + 1 <= p) add(1, 1, n, q + 1, p, -1);
        last2[col] = p;
        last1[col] = i;
        ans = max(ans, mx[1]);
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
