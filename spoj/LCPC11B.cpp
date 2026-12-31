#include <bits/stdc++.h>
using namespace std;

/* Co-Prime: count integers in [A,B] that are coprime to N.
 * f(X) = #{k in [1,X] : gcd(k,N)=1} = sum over squarefree products d of the
 * distinct primes of N of mu(d) * floor(X/d), i.e. plain inclusion-exclusion
 * (N <= 1e9 has at most 9 distinct primes). */

typedef long long ll;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    for (int tc = 1; tc <= T; tc++) {
        ll A, B, N;
        scanf("%lld %lld %lld", &A, &B, &N);
        vector<ll> pr;
        ll m = N;
        for (ll d = 2; d * d <= m; d++) {
            if (m % d == 0) {
                pr.push_back(d);
                while (m % d == 0) m /= d;
            }
        }
        if (m > 1) pr.push_back(m);
        int k = (int)pr.size();
        auto f = [&](ll X) -> ll {
            if (X <= 0) return 0;
            ll tot = 0;
            for (int mask = 0; mask < (1 << k); mask++) {
                ll d = 1;
                int bits = 0;
                for (int i = 0; i < k; i++)
                    if (mask >> i & 1) { d *= pr[i]; bits++; }
                ll c = X / d;
                tot += (bits & 1) ? -c : c;
            }
            return tot;
        };
        printf("Case #%d: %lld\n", tc, f(B) - f(A - 1));
    }
    return 0;
}
