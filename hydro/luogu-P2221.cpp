#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

struct Node {
    long long s1;
    long long s2;
    long long s3;
    long long lazy;
};

Node seg[4 * MAXN];
long long pref1[MAXN], pref2[MAXN];

long long gcdll(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b) {
        long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

void apply(int p, int l, int r, long long v) {
    seg[p].s1 += v * (r - l + 1);
    seg[p].s2 += v * (pref1[r] - pref1[l - 1]);
    seg[p].s3 += v * (pref2[r] - pref2[l - 1]);
    seg[p].lazy += v;
}

void push(int p, int l, int r) {
    if (seg[p].lazy == 0) return;
    if (l == r) {
        seg[p].lazy = 0;
        return;
    }
    int mid = (l + r) >> 1;
    long long v = seg[p].lazy;
    apply(p << 1, l, mid, v);
    apply(p << 1 | 1, mid + 1, r, v);
    seg[p].lazy = 0;
}

void update(int p, int l, int r, int ql, int qr, long long v) {
    if (ql <= l && r <= qr) {
        apply(p, l, r, v);
        return;
    }
    push(p, l, r);
    int mid = (l + r) >> 1;
    if (ql <= mid) update(p << 1, l, mid, ql, qr, v);
    if (qr > mid) update(p << 1 | 1, mid + 1, r, ql, qr, v);
    seg[p].s1 = seg[p << 1].s1 + seg[p << 1 | 1].s1;
    seg[p].s2 = seg[p << 1].s2 + seg[p << 1 | 1].s2;
    seg[p].s3 = seg[p << 1].s3 + seg[p << 1 | 1].s3;
}

Node query(int p, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return seg[p];
    push(p, l, r);
    int mid = (l + r) >> 1;
    if (qr <= mid) return query(p << 1, l, mid, ql, qr);
    if (ql > mid) return query(p << 1 | 1, mid + 1, r, ql, qr);
    Node a = query(p << 1, l, mid, ql, qr);
    Node b = query(p << 1 | 1, mid + 1, r, ql, qr);
    Node res;
    res.s1 = a.s1 + b.s1;
    res.s2 = a.s2 + b.s2;
    res.s3 = a.s3 + b.s3;
    res.lazy = 0;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    for (int i = 1; i <= n; ++i) {
        pref1[i] = pref1[i - 1] + i;
        pref2[i] = pref2[i - 1] + 1LL * i * i;
    }

    int N = n - 1;

    while (m--) {
        char op;
        cin >> op;
        if (op == 'C') {
            int l, r;
            long long v;
            cin >> l >> r >> v;
            if (l <= r - 1) {
                update(1, 1, N, l, r - 1, v);
            }
        } else {
            int l, r;
            cin >> l >> r;
            if (l >= r) {
                cout << "0/1\n";
                continue;
            }

            Node res = query(1, 1, N, l, r - 1);
            long long a = l - 1;
            long long k = r - l;

            long long p = res.s2 - a * res.s1;
            long long q = res.s3 - a * res.s2 - a * p;
            long long num = (k + 1) * p - q;

            long long len = r - l + 1;
            long long den = len * (len - 1) / 2;
            long long g = gcdll(num, den);

            cout << num / g << '/' << den / g << '\n';
        }
    }

    return 0;
}
