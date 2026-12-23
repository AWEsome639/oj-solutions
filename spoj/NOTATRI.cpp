#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    while (cin >> n && n != 0) {
        vector<long long> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];

        sort(a.begin(), a.end());

        long long ans = 0;

        // Fix the largest side a[k], and count pairs with a[i] + a[j] < a[k].
        for (int k = 2; k < n; ++k) {
            int i = 0;
            int j = k - 1;

            while (i < j) {
                if (a[i] + a[j] < a[k]) {
                    // All pairs (i, t) with i < t <= j are invalid.
                    ans += (j - i);
                    ++i;
                } else {
                    --j;
                }
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
