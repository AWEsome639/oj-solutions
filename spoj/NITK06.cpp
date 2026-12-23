#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<long long> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        bool ok = true;
        for (int i = 0; i + 1 < n; ++i) {
            if (a[i] > a[i + 1]) { ok = false; break; }
            a[i + 1] -= a[i];
            a[i] = 0;
        }
        if (n > 0 && a[n - 1] != 0) ok = false;
        cout << (ok ? "YES\n" : "NO\n");
    }
    return 0;
}
