#include <bits/stdc++.h>
using namespace std;

// ABC473 F - A/AB Insertion
// Invariant/characterization (verified by brute force BFS):
//   T is buildable from "" with insertions of "A" and "AB"
//   <=>  every prefix of T has (#B) <= (#A).
// (Deleting "AB" pairs a B with an earlier FREE A; a lone A may be deleted any
//  time, so the reachable language is exactly the prefix-balanced one.)
// For substring S[l..r] with value v = +1 for 'A' and -1 for 'B' and prefix
// sums P, the condition becomes  min_{k in [l,r]} P_k >= P_{l-1}.
// Point updates shift a suffix of P, so a lazy segment tree handles both.

struct SegTree {
    int n;
    vector<long long> mn, add;
    void init(const vector<long long> &a) {
        n = 1;
        while (n < (int)a.size()) n <<= 1;
        mn.assign(2 * n, 0);
        add.assign(2 * n, 0);
        for (int i = 0; i < (int)a.size(); i++) mn[n + i] = a[i];
        for (int i = (int)a.size(); i < n; i++) mn[n + i] = (long long)4e18;
        for (int i = n - 1; i >= 1; i--) mn[i] = min(mn[2 * i], mn[2 * i + 1]);
    }
    void apply(int x, long long v) { mn[x] += v; add[x] += v; }
    void push(int x) {
        if (add[x]) { apply(2 * x, add[x]); apply(2 * x + 1, add[x]); add[x] = 0; }
    }
    void upd(int x, int l, int r, int ql, int qr, long long v) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) { apply(x, v); return; }
        push(x);
        int m = (l + r) >> 1;
        upd(2 * x, l, m, ql, qr, v);
        upd(2 * x + 1, m + 1, r, ql, qr, v);
        mn[x] = min(mn[2 * x], mn[2 * x + 1]);
    }
    long long qry(int x, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return (long long)4e18;
        if (ql <= l && r <= qr) return mn[x];
        push(x);
        int m = (l + r) >> 1;
        return min(qry(2 * x, l, m, ql, qr), qry(2 * x + 1, m + 1, r, ql, qr));
    }
    void upd(int l, int r, long long v) { if (l <= r) upd(1, 0, n - 1, l, r, v); }
    long long qry(int l, int r) { if (l > r) return (long long)4e18; return qry(1, 0, n - 1, l, r); }
};

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    static char buf[500005];
    scanf("%s", buf);
    vector<int> v(n);              // 1-based positions 1..n
    vector<long long> P(n);        // P[i] = prefix sum up to position i+1
    long long run = 0;
    for (int i = 0; i < n; i++) {
        v[i] = (buf[i] == 'A') ? 1 : -1;
        run += v[i];
        P[i] = run;
    }
    SegTree st;
    st.init(P);
    int q;
    scanf("%d", &q);
    while (q--) {
        int t;
        scanf("%d", &t);
        if (t == 1) {
            int i;
            char c[8];
            scanf("%d %s", &i, c);
            int nv = (c[0] == 'A') ? 1 : -1;
            int idx = i - 1;
            if (nv != v[idx]) {
                long long d = nv - v[idx];
                v[idx] = nv;
                st.upd(idx, n - 1, d);   // P_j for j >= i-1 shifts by d
            }
        } else {
            int l, r;
            scanf("%d %d", &l, &r);
            long long base = (l == 1) ? 0LL : st.qry(l - 2, l - 2);
            long long mn = st.qry(l - 1, r - 1);
            printf("%s\n", (mn >= base) ? "Yes" : "No");
        }
    }
    return 0;
}
