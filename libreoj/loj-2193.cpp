#include <bits/stdc++.h>
// 2193: table cell (i,j) = sigma(gcd(i,j)); sum of cells with value <= a, mod 2^31
// offline: sort queries by a, activate divisors d by sigma(d), BIT over mu convolution.
using namespace std;

typedef long long ll;
const int MAXN = 100000;

int mu[MAXN + 1];
ll sigma[MAXN + 1];
vector<int> primes;
bool comp[MAXN + 1];

void sieve() {
    mu[1] = 1;
    for (int i = 2; i <= MAXN; i++) {
        if (!comp[i]) { primes.push_back(i); mu[i] = -1; }
        for (int p : primes) {
            if ((ll)i * p > MAXN) break;
            comp[i * p] = true;
            if (i % p == 0) { mu[i * p] = 0; break; }
            else mu[i * p] = -mu[i];
        }
    }
    for (int d = 1; d <= MAXN; d++)
        for (int m = d; m <= MAXN; m += d) sigma[m] += d;
}

ll bit[MAXN + 1];
void bitAdd(int i, ll v) { for (; i <= MAXN; i += i & -i) bit[i] += v; }
ll bitSum(int i) { ll r = 0; for (; i > 0; i -= i & -i) r += bit[i]; return r; }

struct Query { int n, m, a, id; };

int main() {
    sieve();
    int Q;
    scanf("%d", &Q);
    vector<Query> qs(Q);
    for (int i = 0; i < Q; i++) {
        scanf("%d %d %d", &qs[i].n, &qs[i].m, &qs[i].a);
        qs[i].id = i;
    }
    sort(qs.begin(), qs.end(), [](const Query& x, const Query& y) { return x.a < y.a; });

    vector<int> ds(MAXN);
    iota(ds.begin(), ds.end(), 1);
    sort(ds.begin(), ds.end(), [](int x, int y) { return sigma[x] < sigma[y]; });

    vector<ll> ans(Q, 0);
    int ptr = 0;
    for (const auto& q : qs) {
        while (ptr < MAXN && sigma[ds[ptr]] <= q.a) {
            int d = ds[ptr++];
            ll w = sigma[d];
            for (int k = 1; k * d <= MAXN; k++)
                if (mu[k] != 0) bitAdd(d * k, w * mu[k]);
        }
        int n = q.n, m = q.m;
        if (n > m) swap(n, m);
        ll res = 0;
        for (int l = 1, r; l <= n; l = r + 1) {
            r = min(n / (n / l), m / (m / l));
            ll g = bitSum(r) - bitSum(l - 1);
            res += g * (ll)(n / l) * (ll)(m / l);
        }
        ans[q.id] = res;
    }

    const ll MOD = 1LL << 31;
    for (int i = 0; i < Q; i++) {
        ll v = ans[i] % MOD;
        if (v < 0) v += MOD;
        printf("%lld\n", v);
    }
    return 0;
}
