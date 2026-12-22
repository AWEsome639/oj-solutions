#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t; cin >> t;
    while (t--) {
        int n, x;
        cin >> n >> x;
        vector<int> a(n), b(n);
        for (int &v : a) cin >> v;
        for (int &v : b) cin >> v;
        sort(a.begin(), a.end());
        sort(b.rbegin(), b.rend());
        bool ok = true;
        for (int i = 0; i < n; ++i) {
            if (a[i] + b[i] > x) {
                ok = false;
                break;
            }
        }
        cout << (ok ? "Yes\n" : "No\n");
    }
}