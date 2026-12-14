#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

long long pw(long long base, long long e) {
    long long r = 1, b = base;
    while (e) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}

int main() {
    long long n, m;
    cin >> n >> m;
    if (n > m) swap(n, m);
    long long a[9] = {0, 2, 12, 112, 912, 7136, 56768, 453504, 3626752};
    long long b[9] = {0, 4, 36, 336, 2688, 21312, 170112, 1360128, 10879488};
    long long ans;
    if (n == 1) {
        ans = pw(2, m);
    } else if (n == m) {
        ans = a[n];
    } else {
        ans = b[n] * pw(3, m - n - 1) % MOD;
    }
    cout << ans << "\n";
    return 0;
}
// Time: O(log m), Memory: O(1)
