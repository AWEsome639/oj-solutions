#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    cin >> N;
    long long lim = 0;
    while ((lim + 1) * (lim + 1) <= N) ++lim;
    vector<int> mu(lim + 1, 1);
    vector<int> vis(lim + 1, 0);
    vector<int> primes;
    mu[1] = 1;
    for (int i = 2; i <= lim; ++i) {
        if (!vis[i]) { primes.push_back(i); mu[i] = -1; }
        for (size_t k = 0; k < primes.size(); ++k) {
            int p = primes[k];
            long long prod = (long long)i * p;
            if (prod > lim) break;
            vis[prod] = 1;
            if (i % p == 0) { mu[prod] = 0; break; }
            else mu[prod] = -mu[i];
        }
    }
    long long ans = 0;
    for (long long d = 1; d <= lim; ++d) {
        ans += (long long)mu[d] * (N / (d * d));
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(sqrt N), Memory: O(sqrt N)
