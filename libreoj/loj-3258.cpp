#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<long double> v(n), len(n);
    for (int i = 0; i < n; i++) { long long x; cin >> x; v[i] = (long double)x; }
    for (int i = 0; i < n; i++) { long long x; cin >> x; len[i] = (long double)x; }

    int m;
    cin >> m;
    vector<long double> a(m > 1 ? m - 1 : 0);
    for (int i = 0; i + 1 < m; i++) { long long x; cin >> x; a[i] = (long double)x; }
    vector<long long> f(m);
    for (int i = 0; i < m; i++) cin >> f[i];

    int q;
    cin >> q;
    string out;
    out.reserve((size_t)q * 8);
    while (q--) {
        long long s, t;
        cin >> s >> t;
        long double T = (long double)(t - s);

        long double s0 = 0;
        for (int i = 0; i < n; i++) s0 += len[i] / v[i];
        if (s0 <= T) {
            out += "0\n";
            continue;
        }

        long long ans = f[m - 1];
        if (m > 1) {
            int lo = 0, hi = (int)a.size() - 1, pos = -1;
            while (lo <= hi) {
                int mid = (lo + hi) / 2;
                long double S = 0;
                for (int i = 0; i < n; i++) S += len[i] / (v[i] + a[mid]);
                if (S <= T) { pos = mid; hi = mid - 1; }
                else lo = mid + 1;
            }
            if (pos >= 0) ans = f[pos];
        }
        out += to_string(ans);
        out += "\n";
    }
    cout << out;
    return 0;
}
