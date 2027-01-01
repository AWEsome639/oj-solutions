#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<int> w(n);
        int mx = 0, sum = 0;
        for (int i = 0; i < n; i++) {
            cin >> w[i];
            mx = max(mx, w[i]);
            sum += w[i];
        }
        if (k >= n) {
            cout << mx << "\n";
            continue;
        }
        auto fit = [&](int cap) -> bool {
            int bags = 1, cur = 0;
            for (int x : w) {
                if (cur + x > cap) {
                    bags++;
                    cur = x;
                } else {
                    cur += x;
                }
            }
            return bags <= k;
        };
        int lo = mx, hi = sum;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            if (fit(mid)) hi = mid;
            else lo = mid + 1;
        }
        cout << lo << "\n";
    }
    return 0;
}
