#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100005;

int lc[MAXN], rc[MAXN], npl[MAXN];
int val[MAXN], dsu[MAXN], topHeap[MAXN];

int mergeHeap(int a, int b) {
    if (a == 0) return b;
    if (b == 0) return a;
    if (val[a] < val[b]) swap(a, b);

    rc[a] = mergeHeap(rc[a], b);
    if (npl[lc[a]] < npl[rc[a]]) swap(lc[a], rc[a]);
    npl[a] = npl[rc[a]] + 1;
    return a;
}

int findSet(int x) {
    int r = x;
    while (dsu[r] != r) r = dsu[r];
    while (dsu[x] != x) {
        int p = dsu[x];
        dsu[x] = r;
        x = p;
    }
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n) {
        for (int i = 1; i <= n; ++i) {
            cin >> val[i];
            lc[i] = rc[i] = 0;
            npl[i] = 1;
            dsu[i] = i;
            topHeap[i] = i;
        }

        int m;
        cin >> m;

        while (m--) {
            int x, y;
            cin >> x >> y;

            int rx = findSet(x);
            int ry = findSet(y);

            if (rx == ry) {
                cout << -1 << '\n';
                continue;
            }

            int hx = topHeap[rx];
            int ax = hx;
            hx = mergeHeap(lc[ax], rc[ax]);
            lc[ax] = rc[ax] = 0;
            npl[ax] = 1;
            val[ax] /= 2;
            hx = mergeHeap(hx, ax);

            int hy = topHeap[ry];
            int ay = hy;
            hy = mergeHeap(lc[ay], rc[ay]);
            lc[ay] = rc[ay] = 0;
            npl[ay] = 1;
            val[ay] /= 2;
            hy = mergeHeap(hy, ay);

            int h = mergeHeap(hx, hy);
            dsu[ry] = rx;
            topHeap[rx] = h;

            cout << val[h] << '\n';
        }
    }

    return 0;
}
