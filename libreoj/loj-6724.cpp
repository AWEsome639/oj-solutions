#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<int> P(n), X(n);
    int mx = 0;
    for (int i = 0; i < n; ++i) {
        scanf("%d %d", &P[i], &X[i]);
        if (P[i] > mx) mx = P[i];
    }

    int lim = (int)sqrt((double)mx) + 2;
    vector<char> comp(lim + 1, 0);
    vector<int> primes;
    for (int i = 2; i <= lim; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            for (ll j = (ll)i * i; j <= lim; j += i) comp[(size_t)j] = 1;
        }
    }

    for (int q = 0; q < n; ++q) {
        int p = P[q], x = X[q];
        if (p == 1) { printf("1\n"); continue; }

        ll res = 1;
        int rem = p;
        for (size_t i = 0; i < primes.size(); ++i) {
            int pr = primes[i];
            if ((ll)pr * pr > rem) break;
            if (rem % pr != 0) continue;
            rem /= pr;
            ll add;
            if (x % pr == 0) add = (pr % 4 == 1) ? (2LL * pr - 1) : 1LL;
            else             add = (pr % 4 == 1) ? (ll)(pr - 1)    : (ll)(pr + 1);
            res *= add;
        }
        if (rem > 1) {
            int pr = rem;
            ll add;
            if (x % pr == 0) add = (pr % 4 == 1) ? (2LL * pr - 1) : 1LL;
            else             add = (pr % 4 == 1) ? (ll)(pr - 1)    : (ll)(pr + 1);
            res *= add;
        }
        printf("%lld\n", res);
    }
    return 0;
}
