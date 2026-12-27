#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int d;
    cin >> d;
    while (d--) {
        int n, m;
        cin >> n >> m;
        vector<int> a(m), b(m);
        for (int i = 0; i < m; ++i) {
            cin >> a[i] >> b[i];
        }
        vector<bool> active(m, false);
        vector<bool> R(n + 1, true);
        for (int i = 0; i < m; ++i) {
            int x = a[i], y = b[i];
            if (R[y]) {
                active[i] = true;
                R[y] = false;
                R[x] = true;
            }
        }
        vector<int> G(n + 1);
        for (int v = 1; v <= n; ++v) G[v] = v;
        vector<bool> extra(n + 1, false);
        for (int i = m - 1; i >= 0; --i) {
            int x = a[i], y = b[i];
            if (active[i]) {
                extra[G[y]] = true;
            }
            G[y] = G[x];
        }
        vector<bool> inF0(n + 1, false);
        for (int v = 1; v <= n; ++v) {
            inF0[G[v]] = true;
        }
        int cntF0 = 0;
        for (int v = 2; v <= n; ++v) {
            if (inF0[v]) cntF0++;
        }
        int cntExtra = 0;
        for (int v = 2; v <= n; ++v) {
            if (extra[v] && !inF0[v]) cntExtra++;
        }
        cout << 2 * cntF0 + cntExtra << "\n";
    }
    return 0;
}
