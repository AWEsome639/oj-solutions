#include <bits/stdc++.h>
using namespace std;

// LOJ 4862 Zbiory 1
// Base A_j = { v : j | v }. Derived sets via union / intersection / complement.
// Bitset per set; answer membership queries.

const int MAXN = 50000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<bitset<MAXN>> a(n + m + 1);

    for (int j = 1; j <= n; ++j) {
        for (int v = j; v <= n; v += j) {
            a[j].set(v - 1);
        }
    }

    for (int i = 1; i <= m; ++i) {
        int t;
        cin >> t;
        int id = n + i;
        if (t == 1) {
            int x, y;
            cin >> x >> y;
            a[id] = a[x] | a[y];
        } else if (t == 2) {
            int x, y;
            cin >> x >> y;
            a[id] = a[x] & a[y];
        } else {
            int x;
            cin >> x;
            a[id] = ~a[x];
        }
    }

    string out;
    out.reserve(q * 4);
    while (q--) {
        int x, v;
        cin >> x >> v;
        out += a[x].test(v - 1) ? "TAK\n" : "NIE\n";
    }
    cout << out;
    return 0;
}
