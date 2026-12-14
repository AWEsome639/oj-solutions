#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k, s;
    cin >> k >> s;
    long long ans = LLONG_MAX;
    for (long long r = 1; ; r++) {
        long long minSum = r * (2 * k + r + 1) / 2;
        if (minSum > s) break;
        long long L = s - minSum;
        long long ill = k + (L + r - 1) / r;
        ans = min(ans, ill);
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(sqrt(s)), Memory: O(1)
