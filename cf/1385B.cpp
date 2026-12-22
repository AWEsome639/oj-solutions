#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> p(2 * n);
        for (int i = 0; i < 2 * n; ++i) cin >> p[i];
        set<int> seen;
        vector<int> res;
        for (int i = 0; i < 2 * n; ++i) {
            if (!seen.count(p[i])) {
                res.push_back(p[i]);
                seen.insert(p[i]);
            }
        }
        for (int i = 0; i < res.size(); ++i) {
            cout << res[i];
            if (i + 1 < res.size()) cout << ' ';
        }
        cout << '\n';
    }
    return 0;
}