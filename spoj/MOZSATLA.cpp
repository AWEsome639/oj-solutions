#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0); cin.tie(0);
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> x(n), need(n+1), a(n+1);
        for (int i = 1; i < n; ++i) cin >> x[i];
        need[n] = 1;
        for (int i = n-1; i >= 1; --i) {
            if (x[i] == 0) need[i] = need[i+1];
            else if (x[i] == 1) need[i] = 1;
            else need[i] = need[i+1]+1;
        }
        a[1] = need[1];
        for (int i = 1; i < n; ++i) {
            if (x[i] == 0) a[i+1] = a[i];
            else if (x[i] == 1) a[i+1] = max(need[i+1], a[i]+1);
            else a[i+1] = need[i+1];
        }
        for (int i = 1; i <= n; ++i) {
            cout << a[i] << " \n"[i==n];
        }
    }
    return 0;
}