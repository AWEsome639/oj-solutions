#include <bits/stdc++.h>
using namespace std;

// Values a[i], b[i], x[i] are below 100000.
// Therefore a[i] + x[i] is below 200000, which fits in 18 bits.
static const int BITS = 17;
static const int MAXV = (1 << 18) - 1;

int n, m;
vector<int> lc, rc, cnt, roots;

// Insert one value into a persistent segment tree.
int update(int prev, int l, int r, int pos) {
    int cur = (int)lc.size();
    lc.push_back(lc[prev]);
    rc.push_back(rc[prev]);
    cnt.push_back(cnt[prev] + 1);

    if (l != r) {
        int mid = (l + r) >> 1;
        if (pos <= mid) {
            lc[cur] = update(lc[prev], l, mid, pos);
        } else {
            rc[cur] = update(rc[prev], mid + 1, r, pos);
        }
    }
    return cur;
}

// Count values in [ql, qr] among the difference of two versions.
int query(int u, int v, int l, int r, int ql, int qr) {
    if (qr < l || r < ql || cnt[v] == cnt[u]) {
        return 0;
    }
    if (ql <= l && r <= qr) {
        return cnt[v] - cnt[u];
    }

    int mid = (l + r) >> 1;
    int res = 0;
    if (ql <= mid) {
        res += query(lc[u], lc[v], l, mid, ql, qr);
    }
    if (qr > mid) {
        res += query(rc[u], rc[v], mid + 1, r, ql, qr);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    lc.reserve((size_t)n * 20 + 5);
    rc.reserve((size_t)n * 20 + 5);
    cnt.reserve((size_t)n * 20 + 5);

    // Node 0 is the empty tree.
    lc.push_back(0);
    rc.push_back(0);
    cnt.push_back(0);

    roots.assign(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        int a;
        cin >> a;
        roots[i] = update(roots[i - 1], 0, MAXV, a);
    }

    for (int i = 1; i <= m; ++i) {
        int b, x, l, r;
        cin >> b >> x >> l >> r;

        int prefix = 0;

        for (int k = BITS; k >= 0; --k) {
            int bit = (b >> k) & 1;
            int want = bit ^ 1;

            // Try to make the k-th bit of (a + x) equal to want.
            int cand = prefix | (want << k);
            int len = 1 << k;

            // (a + x) has prefix cand, so a lies in this interval.
            int ql = cand - x;
            int qr = cand + len - 1 - x;

            bool possible = false;

            if (qr >= 0 && ql <= MAXV) {
                if (ql < 0) {
                    ql = 0;
                }
                if (qr > MAXV) {
                    qr = MAXV;
                }

                if (query(roots[l - 1], roots[r], 0, MAXV, ql, qr) > 0) {
                    possible = true;
                }
            }

            if (possible) {
                prefix = cand;
            } else {
                prefix |= (bit << k);
            }
        }

        cout << (b ^ prefix) << '\n';
    }

    return 0;
}
