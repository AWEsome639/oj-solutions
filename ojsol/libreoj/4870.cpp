#include <bits/stdc++.h>
using namespace std;

// LOJ 4870 Akwarium
// Count triples of positive integers (a, b, h) with a <= b, such that
// a^2 + b^2 + h^2 = d^2 for some integer d <= n.
// Precompute g[s] = number of pairs 1 <= a <= b with a^2 + b^2 = s,
// then for every (d, h) add g[d^2 - h^2].

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    long long n2 = 1LL * n * n;
    vector<unsigned int> g(static_cast<size_t>(n2) + 1, 0);

    for (int a = 1; a <= n; ++a) {
        long long a2 = 1LL * a * a;
        for (int b = a; b <= n; ++b) {
            long long s = a2 + 1LL * b * b;
            if (s > n2) break;
            g[static_cast<size_t>(s)]++;
        }
    }

    long long ans = 0;
    for (int d = 1; d <= n; ++d) {
        long long d2 = 1LL * d * d;
        for (int h = 1; h < d; ++h) {
            long long s = d2 - 1LL * h * h;
            if (s >= 1) ans += g[static_cast<size_t>(s)];
        }
    }

    cout << ans << '\n';
    return 0;
}
