#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;

// g = phi * phi (Dirichlet convolution), multiplicative.
// answer(n) = sum_{i,j<=n} phi(gcd(i,j)) = 2*sum_{m<=n} g(m) - sum_{m<=n} phi(m).
// low[i] = p^e, where p is the smallest prime factor of i and e its exponent.
// low[i] == 0 marks i as prime.
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    vector<int> q(T);
    int mx = 0;
    for (int i = 0; i < T; i++) {
        if (scanf("%d", &q[i]) != 1) return 0;
        if (q[i] > mx) mx = q[i];
    }
    if (mx < 1) mx = 1;

    vector<pair<int, int> > order(T);
    for (int i = 0; i < T; i++) order[i] = make_pair(q[i], i);
    sort(order.begin(), order.end());
    vector<long long> ans(T);

    vector<int> g(mx + 1), phi(mx + 1), low(mx + 1);
    vector<int> primes;
    primes.reserve(mx / 10 + 16);
    g[1] = 1;
    phi[1] = 1;
    for (int i = 2; i <= mx; i++) {
        if (low[i] == 0) {
            primes.push_back(i);
            phi[i] = i - 1;
            g[i] = 2 * (i - 1);
            low[i] = i;
        }
        for (size_t j = 0; j < primes.size(); j++) {
            int p = primes[j];
            long long vv = 1LL * i * p;
            if (vv > mx) break;
            int v = (int)vv;
            if (i % p == 0) {
                phi[v] = phi[i] * p;
                int lp = low[i];
                long long gl = (long long)p * g[lp]
                             + (long long)(lp / p) * (p - 1) * (p - 1);
                g[v] = (int)((long long)g[i / lp] * gl);
                low[v] = lp * p;
                break;
            } else {
                phi[v] = phi[i] * (p - 1);
                g[v] = (int)((long long)g[i] * g[p]);
                low[v] = p;
            }
        }
    }

    long long sumG = 0, sumPhi = 0;
    int ptr = 0;
    for (int n = 1; n <= mx && ptr < T; n++) {
        sumG += g[n];
        sumPhi += phi[n];
        while (ptr < T && order[ptr].first == n) {
            ans[order[ptr].second] = 2 * sumG - sumPhi;
            ptr++;
        }
    }
    for (int i = 0; i < T; i++) printf("%lld\n", ans[i]);
    return 0;
}
