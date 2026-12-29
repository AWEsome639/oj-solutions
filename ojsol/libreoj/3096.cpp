#include <bits/stdc++.h>
using namespace std;

typedef long long LL;

int gcd(int a, int b) { return !b ? a : gcd(b, a % b); }

int P, Q, n, m;
LL T;
vector<int> A, B;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> P >> Q >> n >> m >> T;
    A.resize(n);
    B.resize(m);
    for (int i = 0; i < n; ++i) cin >> A[i];
    for (int i = 0; i < m; ++i) cin >> B[i];

    if (P > Q) {
        swap(P, Q);
        swap(n, m);
        swap(A, B);
    }

    int g = gcd(P, Q);
    int lgt = Q / g;

    vector<int> val(Q, 0), col(Q, 0);
    for (int b : B) val[b] = 1;

    vector<vector<int>> cyc;
    vector<vector<LL>> pre;
    vector<LL> w;

    for (int x = 0; x < Q; ++x) {
        if (col[x]) continue;
        int cid = (int)cyc.size();
        vector<int> list;
        for (int u = x; col[u] == 0; u = (u + P) % Q) {
            col[u] = cid + 1;
            list.push_back(u);
        }
        int len = (int)list.size();
        LL tot = 0;
        for (int u : list) tot += val[u];
        w.push_back(tot);

        vector<int> dbl = list;
        for (int u : list) dbl.push_back(u);
        vector<LL> ps((int)dbl.size() + 1, 0);
        for (int i = 0; i < (int)dbl.size(); ++i)
            ps[i + 1] = ps[i] + val[dbl[i]];
        cyc.push_back(list);
        pre.push_back(ps);
    }

    vector<int> pos(Q, 0);
    for (int c = 0; c < (int)cyc.size(); ++c)
        for (int i = 0; i < (int)cyc[c].size(); ++i)
            pos[cyc[c][i]] = i;

    LL ans = 0;
    for (int a : A) {
        if (a >= T) continue;
        LL k = (T - 1 - a) / P;
        int cid = col[a] - 1;
        LL full = k / lgt;
        LL rem = k % lgt;
        ans += full * w[cid];
        int p = pos[a];
        ans += pre[cid][p + (int)rem + 1] - pre[cid][p + 1];
        ans += val[a];
    }

    cout << ans << '\n';
    return 0;
}
