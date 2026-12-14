#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long type, n, m, p;
    if (!(cin >> type >> n >> m >> p)) return 0;
    (void)type;

    // The answer is C(n - m + 1, m) * m!.
    // This simplifies to the product of m consecutive integers:
    // (n - 2m + 2) * ... * (n - m + 1).
    long long ans = 1 % p;
    long long low = n - 2 * m + 2;
    long long high = n - m + 1;

    for (long long x = low; x <= high; ++x) {
        ans = ans * (x % p) % p;
    }

    cout << ans << '\n';
    return 0;
}
