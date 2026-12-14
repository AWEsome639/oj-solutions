#include <bits/stdc++.h>
using namespace std;

const int P[25] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97};
int E[101][25];

int n, q;
vector<array<unsigned char,25>> mx, mn;
vector<int> lazy;

void apply(int o, int c) {
    for (int i = 0; i < 25; i++) {
        mx[o][i] = E[c][i];
        mn[o][i] = E[c][i];
    }
    lazy[o] = c;
}
void pushdown(int o) {
    if (lazy[o] != -1) {
        apply(o << 1, lazy[o]);
        apply(o << 1 | 1, lazy[o]);
        lazy[o] = -1;
    }
}
void pull(int o) {
    for (int i = 0; i < 25; i++) {
        mx[o][i] = max(mx[o<<1][i], mx[o<<1|1][i]);
        mn[o][i] = min(mn[o<<1][i], mn[o<<1|1][i]);
    }
}
void build(int o, int l, int r, vector<int>& a) {
    lazy[o] = -1;
    if (l == r) { apply(o, a[l]); lazy[o] = -1; return; }
    int mid = (l+r)>>1;
    build(o<<1, l, mid, a);
    build(o<<1|1, mid+1, r, a);
    pull(o);
}
void update(int o, int l, int r, int ql, int qr, int c) {
    if (ql <= l && r <= qr) { apply(o, c); return; }
    pushdown(o);
    int mid = (l+r)>>1;
    if (ql <= mid) update(o<<1, l, mid, ql, qr, c);
    if (qr > mid) update(o<<1|1, mid+1, r, ql, qr, c);
    pull(o);
}
struct Res { array<unsigned char,25> mx, mn; };
Res query(int o, int l, int r, int ql, int qr) {
    if (ql <= l && r <= qr) { Res z; z.mx = mx[o]; z.mn = mn[o]; return z; }
    pushdown(o);
    int mid = (l+r)>>1;
    if (qr <= mid) return query(o<<1, l, mid, ql, qr);
    if (ql > mid) return query(o<<1|1, mid+1, r, ql, qr);
    Res A = query(o<<1, l, mid, ql, qr);
    Res B = query(o<<1|1, mid+1, r, ql, qr);
    Res z;
    for (int i = 0; i < 25; i++) {
        z.mx[i] = max(A.mx[i], B.mx[i]);
        z.mn[i] = min(A.mn[i], B.mn[i]);
    }
    return z;
}
long long pw(long long a, int e, long long mod) {
    long long r = 1 % mod; a %= mod;
    while (e--) r = r * a % mod;
    return r;
}
int main() {
    for (int v = 1; v <= 100; v++) {
        int x = v;
        for (int i = 0; i < 25; i++) {
            int e = 0;
            while (x % P[i] == 0) { x /= P[i]; e++; }
            E[v][i] = e;
        }
    }
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> q;
    vector<int> a(n+1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    mx.assign(4*n+5, {});
    mn.assign(4*n+5, {});
    lazy.assign(4*n+5, -1);
    build(1, 1, n, a);
    while (q--) {
        char op; int x, y, p;
        cin >> op >> x >> y >> p;
        if (op == 'C') { update(1, 1, n, x, y, p); continue; }
        Res R = query(1, 1, n, x, y);
        long long mod = p, ans = 1 % mod;
        if (op == 'L') {
            for (int i = 0; i < 25; i++) ans = ans * pw(P[i], R.mx[i], mod) % mod;
        } else if (op == 'G') {
            for (int i = 0; i < 25; i++) ans = ans * pw(P[i], R.mn[i], mod) % mod;
        } else {
            for (int i = 0; i < 25; i++) ans = ans * (R.mn[i] + 1) % mod;
        }
        cout << ans << "\n";
    }
    return 0;
}
// Time: O((n+q) * 25 * log n), Memory: O(25 n)
