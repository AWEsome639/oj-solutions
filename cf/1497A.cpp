#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    while (t--) {
        int n; cin >> n;
        vector<int> cnt(101, 0), res;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) {
            cin >> a[i];
            cnt[a[i]]++;
        }
        // First print all unique elements in increasing order
        for (int i = 0; i <= 100; ++i) {
            if (cnt[i]) {
                res.push_back(i);
                cnt[i]--;
            }
        }
        // Then print remaining duplicates in any order
        for (int i = 0; i <= 100; ++i) {
            while (cnt[i] > 0) {
                res.push_back(i);
                cnt[i]--;
            }
        }
        for (int i = 0; i < (int)res.size(); ++i) {
            cout << res[i];
            if (i + 1 < (int)res.size()) cout << ' ';
        }
        cout << '\n';
    }
    return 0;
}