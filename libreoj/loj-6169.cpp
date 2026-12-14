#include <bits/stdc++.h>
using namespace std;

struct Node {
    int lc, rc, sum;
    unsigned long long hsh;
};
vector<Node> tr;
vector<unsigned long long> w;

int newNode() { tr.push_back({0, 0, 0, 0ULL}); return (int)tr.size() - 1; }

int insert(int prev, int l, int r, int pos) {
    int cur = newNode();
    tr[cur].sum = tr[prev].sum + 1;
    tr[cur].hsh = tr[prev].hsh + w[pos];
    if (l == r) return cur;
    int mid = (l + r) >> 1;
    if (pos <= mid) {
        tr[cur].lc = insert(tr[prev].lc, l, mid, pos);
        tr[cur].rc = tr[prev].rc;
    } else {
        tr[cur].lc = tr[prev].lc;
        tr[cur].rc = insert(tr[prev].rc, mid + 1, r, pos);
    }
    return cur;
}

void collect(int A, int Ar, int B, int Br, int l, int r,
             vector<pair<int, int> >& d, bool& stop) {
    if (stop) return;
    if (tr[A].hsh - tr[Ar].hsh == tr[B].hsh - tr[Br].hsh) return;
    if (l == r) {
        d.push_back(make_pair(l, (tr[A].sum - tr[Ar].sum) - (tr[B].sum - tr[Br].sum)));
        if (d.size() > 2) stop = true;
        return;
    }
    int mid = (l + r) >> 1;
    collect(tr[A].lc, tr[Ar].lc, tr[B].lc, tr[Br].lc, l, mid, d, stop);
    collect(tr[A].rc, tr[Ar].rc, tr[B].rc, tr[Br].rc, mid + 1, r, d, stop);
}

bool hasBoth(int A, int Ar, int B, int Br, int l, int r, int ql, int qr) {
    if (qr < l || r < ql) return false;
    int sA = tr[A].sum - tr[Ar].sum;
    int sB = tr[B].sum - tr[Br].sum;
    if (sA == 0 || sB == 0) return false;
    if (l == r) return true;
    int mid = (l + r) >> 1;
    return hasBoth(tr[A].lc, tr[Ar].lc, tr[B].lc, tr[Br].lc, l, mid, ql, qr)
        || hasBoth(tr[A].rc, tr[Ar].rc, tr[B].rc, tr[Br].rc, mid + 1, r, ql, qr);
}

int main() {
    int T;
    scanf("%d", &T);
    mt19937_64 rng(20240612ULL);
    while (T--) {
        int n, q;
        scanf("%d%d", &n, &q);
        vector<int> a(n + 1);
        int maxv = 0;
        for (int i = 1; i <= n; i++) {
            scanf("%d", &a[i]);
            maxv = max(maxv, a[i]);
        }
        w.assign(maxv + 1, 0);
        for (int v = 1; v <= maxv; v++) w[v] = rng();
        tr.clear();
        tr.reserve(n * 20 + 5);
        int zero = newNode();
        vector<int> root(n + 1);
        root[0] = zero;
        for (int i = 1; i <= n; i++) root[i] = insert(root[i - 1], 1, maxv, a[i]);
        while (q--) {
            int b1, b2, c1, c2;
            scanf("%d%d%d%d", &b1, &b2, &c1, &c2);
            vector<pair<int, int> > d;
            bool stop = false;
            collect(root[b2], root[b1 - 1], root[c2], root[c1 - 1], 1, maxv, d, stop);
            bool ok = false;
            if (d.empty()) {
                ok = true;
            } else if (d.size() == 2) {
                if (abs(d[0].second) == 1 && abs(d[1].second) == 1
                    && d[0].second != d[1].second) {
                    int lo = min(d[0].first, d[1].first);
                    int hi = max(d[0].first, d[1].first);
                    if (hi - lo > 1) {
                        ok = !hasBoth(root[b2], root[b1 - 1], root[c2], root[c1 - 1],
                                      1, maxv, lo + 1, hi - 1);
                    } else {
                        ok = true;
                    }
                }
            }
            puts(ok ? "YES" : "NO");
        }
    }
    return 0;
}
// Time: O((n+q) log V), Memory: O(n log V)
