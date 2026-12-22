#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n, k;
        cin >> n >> k;
        vector<int> taps(k);
        for (int i = 0; i < k; ++i) {
            cin >> taps[i];
        }
        int res = 0;
        for (int i = 1; i <= n; ++i) {
            int min_time = INT_MAX;
            for (int j = 0; j < k; ++j) {
                min_time = min(min_time, abs(i - taps[j]) + 1);
            }
            res = max(res, min_time);
        }
        cout << res << endl;
    }
    return 0;
}