#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> a(n);
        for (int &x : a) cin >> x;
        bool ok = true;
        for (int i = 1; i < n; ++i) {
            int d = abs(a[i]-a[i-1]);
            if (d != 5 && d != 7) {
                ok = false;
                break;
            }
        }
        cout << (ok ? "YES" : "NO") << '\n';
    }
    return 0;
}