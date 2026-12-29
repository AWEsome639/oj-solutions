#include <bits/stdc++.h>
using namespace std;
int par[1005];
long long rel[1005];
void init(int n) {
    for (int i = 0; i <= n; i++) { par[i] = i; rel[i] = 0; }
}
pair<int,long long> find(int x) {
    if (par[x] == x) return make_pair(x, 0LL);
    pair<int,long long> r = find(par[x]);
    rel[x] += r.second;
    par[x] = r.first;
    return make_pair(par[x], rel[x]);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int w;
    if (!(cin >> w)) return 0;
    while (w--) {
        int n, m;
        cin >> n >> m;
        init(n);
        bool ok = true;
        for (int i = 0; i < m; i++) {
            int s, t; long long v;
            cin >> s >> t >> v;
            int a = s - 1, b = t;
            if (!ok) continue;
            pair<int,long long> fa = find(a);
            pair<int,long long> fb = find(b);
            int ra = fa.first, rb = fb.first;
            long long da = fa.second, db = fb.second;
            if (ra == rb) {
                if (db - da != v) ok = false;
            } else {
                par[ra] = rb;
                rel[ra] = db - da - v;
            }
        }
        cout << (ok ? "true" : "false") << "\n";
    }
    return 0;
}
