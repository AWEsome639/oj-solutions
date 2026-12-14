#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k, a, x, b, y;
    cin >> k >> a >> x >> b >> y;
    auto best = [](long long prod, long long start) {
        return prod * max(0LL, start);
    };
    long long ans = 0;
    ans = max(ans, best(x, k - a));
    ans = max(ans, best(y, k - b));
    // machine 1 starts first, then machine 2
    ans = max(ans, best(x, k - a) + best(y, k - a - b));
    // machine 2 starts first, then machine 1
    ans = max(ans, best(y, k - b) + best(x, k - a - b));
    cout << ans << "\n";
    return 0;
}
// Time: O(1), Memory: O(1)
