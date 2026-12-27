#include <bits/stdc++.h>
using namespace std;

const int MAXM = 200000 + 5;
long long seg[4 * MAXM];
long long D;
long long t = 0;
int cnt = 0;

void update(int node, int l, int r, int pos, long long val) {
    if (l == r) {
        seg[node] = val;
        return;
    }
    int mid = (l + r) / 2;
    if (pos <= mid) update(node * 2, l, mid, pos, val);
    else update(node * 2 + 1, mid + 1, r, pos, val);
    seg[node] = max(seg[node * 2], seg[node * 2 + 1]);
}

long long query(int node, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) return seg[node];
    int mid = (l + r) / 2;
    long long res = LLONG_MIN;
    if (ql <= mid) res = max(res, query(node * 2, l, mid, ql, qr));
    if (qr > mid) res = max(res, query(node * 2 + 1, mid + 1, r, ql, qr));
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    cin >> m >> D;
    for (int i = 0; i < 4 * MAXM; ++i) seg[i] = LLONG_MIN;

    for (int i = 0; i < m; ++i) {
        char op;
        long long x;
        cin >> op >> x;
        if (op == 'A') {
            long long val = ((x % D) + t) % D;
            if (D == 1) val = 0;
            ++cnt;
            update(1, 1, m, cnt, val);
        } else { // Q
            int L = (int)x;
            int l = cnt - L + 1;
            int r = cnt;
            long long ans = query(1, 1, m, l, r);
            cout << ans << '\n';
            t = ans;
        }
    }
    return 0;
}
