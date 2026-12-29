#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<ll> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];
    if (m == 0) { cout << 0 << "\n"; return 0; }
    if (n == 0 || 2LL * m > n) { cout << "Error!" << "\n"; return 0; }
    vector<int> pre(n), nxt(n);
    vector<char> alive(n, 1);
    for (int i = 0; i < n; i++) {
        pre[i] = (i - 1 + n) % n;
        nxt[i] = (i + 1) % n;
    }
    priority_queue<pair<ll,int>> pq;
    for (int i = 0; i < n; i++) pq.push({a[i], i});
    ll ans = 0;
    for (int step = 1; step <= m; step++) {
        ll v; int i;
        while (true) {
            auto cur = pq.top(); pq.pop();
            v = cur.first; i = cur.second;
            if (alive[i] && a[i] == v) break;
        }
        ans += v;
        if (step == m) break;
        int l = pre[i], r = nxt[i];
        if (l == r) break;
        alive[l] = alive[r] = 0;
        ll nv = a[l] + a[r] - a[i];
        a[i] = nv;
        int pl = pre[l], nr = nxt[r];
        pre[i] = pl; nxt[i] = nr;
        nxt[pl] = i; pre[nr] = i;
        pq.push({nv, i});
    }
    cout << ans << "\n";
    return 0;
}
