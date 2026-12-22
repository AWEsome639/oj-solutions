#include <bits/stdc++.h>
using namespace std;
int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int &x : a) cin >> x;
        int l = 0, r = n - 1;
        vector<int> res;
        while (l <= r) {
            if (l == r) res.push_back(a[l++]);
            else {
                res.push_back(a[l++]);
                res.push_back(a[r--]);
            }
        }
        for (int i = 0; i < n; ++i) {
            cout << res[i] << (i + 1 == n ? '\n' : ' ');
        }
    }
    return 0;
}