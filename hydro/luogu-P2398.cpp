#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<int> phi(n + 1);
    for (int i = 0; i <= n; ++i) phi[i] = i;

    for (int i = 2; i <= n; ++i) {
        if (phi[i] == i) {
            for (int j = i; j <= n; j += i) {
                phi[j] -= phi[j] / i;
            }
        }
    }

    long long ans = 0;
    for (int d = 1; d <= n; ++d) {
        long long q = n / d;
        ans += 1LL * phi[d] * q * q;
    }

    cout << ans << '\n';
    return 0;
}
