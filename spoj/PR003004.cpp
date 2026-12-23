#include <bits/stdc++.h>
using namespace std;
long long digitSumUpTo(long long n) {
    if (n < 0) return 0;
    long long res = 0;
    for (long long factor = 1; factor <= n; factor *= 10) {
        long long lower = n % factor;
        long long cur = (n / factor) % 10;
        long long higher = n / (factor * 10);
        res += higher * 45 * factor + (cur * (cur - 1) / 2) * factor + cur * (lower + 1);
        if (factor > n / 10) break;
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        long long a, b;
        cin >> a >> b;
        cout << digitSumUpTo(b) - digitSumUpTo(a - 1) << '\n';
    }
    return 0;
}
