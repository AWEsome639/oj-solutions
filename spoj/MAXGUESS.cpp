#include <bits/stdc++.h>
using namespace std;

// MAXGUESS problem solution
int main() {
    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<int> even, odd;
        for (int i = 0; i < N; ++i) {
            int x;
            cin >> x;
            if (x % 2 == 0) even.push_back(x);
            else odd.push_back(x);
        }
        int ans = 0;
        // For even group
        if (even.size() >= 2) {
            int mx = *max_element(even.begin(), even.end());
            int mn = *min_element(even.begin(), even.end());
            if (mx > mn) {
                int cand = (mx * mx - mn * mn) / 4;
                ans = max(ans, cand);
            }
        }
        // For odd group
        if (odd.size() >= 2) {
            int mx = *max_element(odd.begin(), odd.end());
            int mn = *min_element(odd.begin(), odd.end());
            if (mx > mn) {
                int cand = (mx * mx - mn * mn) / 4;
                ans = max(ans, cand);
            }
        }
        cout << ans << endl;
    }
    return 0;
}
