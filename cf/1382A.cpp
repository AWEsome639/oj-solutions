#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<int> a(n), b(m);
        set<int> s;
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            s.insert(a[i]);
        }
        int ans = -1;
        for (int i = 0; i < m; ++i) {
            cin >> b[i];
            if (ans == -1 && s.count(b[i])) {
                ans = b[i];
            }
        }
        if (ans != -1) {
            cout << "YES\n1 " << ans << '\n';
        } else {
            cout << "NO\n";
        }
    }
    return 0;
}