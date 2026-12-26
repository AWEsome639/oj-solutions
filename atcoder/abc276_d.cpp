#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; i++) cin >> a[i];

    // Remove all factors of 2 and 3 from each number.
    // The remaining "core" must be the same for all numbers.
    long long core = -1;
    vector<int> cnt2(n), cnt3(n);
    for (int i = 0; i < n; i++) {
        long long x = a[i];
        cnt2[i] = 0;
        cnt3[i] = 0;
        while (x % 2 == 0) { x /= 2; cnt2[i]++; }
        while (x % 3 == 0) { x /= 3; cnt3[i]++; }
        if (core == -1) core = x;
        else if (core != x) {
            cout << -1 << endl;
            return 0;
        }
    }

    // We need to make all cnt2 and cnt3 equal.
    // Since we can only decrease (divide by 2 or 3),
    // the target must be the minimum of each.
    int min2 = *min_element(cnt2.begin(), cnt2.end());
    int min3 = *min_element(cnt3.begin(), cnt3.end());

    long long ans = 0;
    for (int i = 0; i < n; i++) {
        ans += (cnt2[i] - min2) + (cnt3[i] - min3);
    }
    cout << ans << endl;
    return 0;
}
