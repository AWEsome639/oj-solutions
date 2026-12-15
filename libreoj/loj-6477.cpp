#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll NEG_INF = -(1LL << 60);

struct SegAddMax {
    int n;
    vector<int> mx, lz;
    void init(const vector<int>& a) {
        int m = (int)a.size();
        n = 1;
        while (n < m) n <<= 1;
        mx.assign(n * 2, 0);
        lz.assign(n * 2, 0);
        for (int i = 0; i < m; ++i) mx[n + i] = a[i];
        for (int i = n - 1; i; --i) mx[i] = max(mx[i << 1], mx[i << 1 | 1]);
    }
    inline void push(int p) {
        if (!lz[p]) return;
        int v = lz[p], l = p << 1, r = l | 1;
        mx[l] += v; lz[l] += v;
        mx[r] += v; lz[r] += v;
        lz[p] = 0;
    }
    void add(int l, int r, int v, int p, int L, int R) {
        if (l <= L && R <= r) { mx[p] += v; lz[p] += v; return; }
        push(p);
        int M = (L + R) >> 1;
        if (l < M) add(l, r, v, p << 1, L, M);
        if (M < r) add(l, r, v, p << 1 | 1, M, R);
        mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
    }
    int qry(int l, int r, int p, int L, int R) {
        if (l <= L && R <= r) return mx[p];
        push(p);
        int M = (L + R) >> 1, z = -1000000000;
        if (l < M) z = max(z, qry(l, r, p << 1, L, M));
        if (M < r) z = max(z, qry(l, r, p << 1 | 1, M, R));
        return z;
    }
    inline void add(int l, int r, int v) { if (l <= r) add(l, r + 1, v, 1, 0, n); }
    inline int qry(int l, int r) { return l <= r ? qry(l, r + 1, 1, 0, n) : -1000000000; }
};

struct SegMax {
    int n;
    vector<ll> mx;
    void init(int m) {
        n = 1;
        while (n < m) n <<= 1;
        mx.assign(n * 2, NEG_INF);
    }
    void upd(int p, ll v) {
        p += n;
        if (mx[p] >= v) return;
        mx[p] = v;
        for (p >>= 1; p; p >>= 1) mx[p] = max(mx[p << 1], mx[p << 1 | 1]);
    }
    ll qry(int l, int r) {
        if (l > r) return NEG_INF;
        ll z = NEG_INF;
        for (l += n, r += n + 1; l < r; l >>= 1, r >>= 1) {
            if (l & 1) z = max(z, mx[l++]);
            if (r & 1) z = max(z, mx[--r]);
        }
        return z;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll t;
    if (!(cin >> n >> t)) return 0;
    vector<ll> l(n), r(n), xs, rems;
    for (int i = 0; i < n; ++i) {
        ll a, b;
        cin >> a >> b;
        l[i] = a;
        r[i] = b - t;
        xs.push_back(l[i]);
        xs.push_back(r[i]);
    }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int m = (int)xs.size();

    for (int i = 0; i < m; ++i) rems.push_back(xs[i] % t);
    sort(rems.begin(), rems.end());
    rems.erase(unique(rems.begin(), rems.end()), rems.end());
    int R = (int)rems.size();

    vector<ll> q(m);
    vector<int> ri(m), A(m, 0), B(m, 0);
    for (int i = 0; i < m; ++i) {
        q[i] = xs[i] / t;
        ri[i] = (int)(lower_bound(rems.begin(), rems.end(), xs[i] % t) - rems.begin());
    }
    vector<vector<int> > ed(m);
    for (int i = 0; i < n; ++i) {
        int a = (int)(lower_bound(xs.begin(), xs.end(), l[i]) - xs.begin());
        int d = (int)(lower_bound(xs.begin(), xs.end(), r[i]) - xs.begin());
        ed[d].push_back(a);
    }

    SegAddMax s1;
    SegMax s2;
    bool ok = false;
    for (int it = 0; it <= 2 * m + 5; ++it) {
        bool changed = false;
        s1.init(A);
        for (int j = 0; j < m; ++j) {
            for (size_t k = 0; k < ed[j].size(); ++k) s1.add(0, ed[j][k], 1);
            int v = s1.qry(0, j);
            if (B[j] < v) {
                B[j] = v;
                changed = true;
                if (B[j] > n) { cout << "no\n"; return 0; }
            }
        }
        if (B[m - 1] > n) { cout << "no\n"; return 0; }

        s2.init(R);
        for (int i = m - 1; i >= 0; --i) {
            s2.upd(ri[i], (ll)B[i] - q[i]);
            ll v = max(s2.qry(ri[i], R - 1), s2.qry(0, ri[i] - 1) + 1) + q[i] - 1;
            if (i) v = max(v, (ll)B[i - 1]);
            else v = max(v, (ll)B[m - 1] - n);
            if (v > A[i]) {
                if (i == 0 || v > n) { cout << "no\n"; return 0; }
                A[i] = (int)v;
                changed = true;
            }
        }
        if (!changed) {
            ok = (B[m - 1] == n);
            break;
        }
    }
    cout << (ok ? "yes\n" : "no\n");
    return 0;
}
// Time: O(m * iterations * log m), m <= 2n, iterations <= 2m+5 (fixed point of Hall constraints), Memory: O(n)
