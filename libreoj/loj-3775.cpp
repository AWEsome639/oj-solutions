#include <bits/stdc++.h>
using namespace std;

const int LOG = 18;
int n, q;
vector<int> S, E;

struct Seg {
    int n;
    vector<pair<int,int>> tree; // (min S, index)
    Seg(int n): n(n), tree(4*n, {INT_MAX, -1}) {}
    void upd(int p, pair<int,int> v, int x, int l, int r) {
        if (l == r) { tree[x] = v; return; }
        int m = (l+r)/2;
        if (p <= m) upd(p, v, x*2, l, m);
        else upd(p, v, x*2+1, m+1, r);
        tree[x] = min(tree[x*2], tree[x*2+1]);
    }
    pair<int,int> qry(int ql, int qr, int x, int l, int r) {
        if (qr < l || r < ql) return {INT_MAX, -1};
        if (ql <= l && r <= qr) return tree[x];
        int m = (l+r)/2;
        return min(qry(ql,qr,x*2,l,m), qry(ql,qr,x*2+1,m+1,r));
    }
    void upd(int p, pair<int,int> v) { upd(p, v, 1, 0, n-1); }
    pair<int,int> qry(int ql, int qr) {
        if (ql > qr) return {INT_MAX, -1};
        return qry(ql, qr, 1, 0, n-1);
    }
};

int main() {
    scanf("%d %d", &n, &q);
    S.resize(n+1); E.resize(n+1);
    vector<int> ord(n);
    for (int i = 1; i <= n; i++) {
        scanf("%d %d", &S[i], &E[i]);
        ord[i-1] = i;
    }
    sort(ord.begin(), ord.end(), [&](int a, int b){ return E[a] < E[b]; });
    vector<int> eSorted(n);
    for (int i = 0; i < n; i++) eSorted[i] = E[ord[i]];

    Seg seg(n);
    for (int i = 0; i < n; i++) seg.upd(i, {S[ord[i]], ord[i]});

    vector<int> prev(n+1);
    for (int i = 1; i <= n; i++) {
        int lo = lower_bound(eSorted.begin(), eSorted.end(), S[i]) - eSorted.begin();
        int hi = upper_bound(eSorted.begin(), eSorted.end(), E[i]) - eSorted.begin() - 1;
        auto res = seg.qry(lo, hi);
        if (res.second == -1) prev[i] = i;
        else prev[i] = res.second;
    }

    vector<vector<int>> up(LOG, vector<int>(n+1));
    for (int i = 1; i <= n; i++) up[0][i] = prev[i];
    for (int j = 1; j < LOG; j++)
        for (int i = 1; i <= n; i++)
            up[j][i] = up[j-1][up[j-1][i]];

    while (q--) {
        int s, t; scanf("%d %d", &s, &t);
        if (s == t) { printf("0\n"); continue; }
        if (S[t] <= E[s] && E[s] <= E[t]) { printf("1\n"); continue; }
        int cur = t, hops = 0;
        for (int j = LOG-1; j >= 0; j--) {
            int nxt = up[j][cur];
            if (nxt != cur && S[nxt] > E[s]) {
                cur = nxt;
                hops += 1 << j;
            }
        }
        int ans = -1;
        if (S[cur] <= E[s] && E[s] <= E[cur]) ans = hops + 1;
        else {
            int x = prev[cur];
            if (S[x] <= E[s] && E[s] <= E[x]) ans = hops + 2;
        }
        if (ans < 0) printf("impossible\n");
        else printf("%d\n", ans);
    }
    return 0;
}
// Time: O((n+q) log n), Memory: O(n log n)
