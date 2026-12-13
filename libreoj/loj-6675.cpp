#include <bits/stdc++.h>
using namespace std;

long long C2(long long x) { return x * (x - 1) / 2; }

long long solve(long long n, long long m, long long k) {
    long long ans = 0;
    for (long long a = 1; a <= min(n, k); ++a) {
        if (a * m < k) continue;
        long long b = min(m, k / a);
        long long r = k - a * b;
        long long q = r / a, h = r % a;
        long long fullCols = b + q;
        long long c4 = C2(a) * C2(fullCols) + C2(h) * fullCols;
        ans = max(ans, c4);
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n, m, k;
    cin >> n >> m >> k;
    long long ans = max(solve(n, m, k), solve(m, n, k));
    cout << ans << '\n';
    return 0;
}
// Time: O(min(n,k)), Memory: O(1)
