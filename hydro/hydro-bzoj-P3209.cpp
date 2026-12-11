// BZOJ 3209 / Luogu P4317: "Hua Shen's Number Theory Problem"
// Answer = product over i in [1,n] of popcount(i), modulo 10000007.
// n <= 1e15, so enumerate the set bits of n from high to low and use
// the binomial table to count how many numbers in [0,n] have k set bits.
#include <cstdio>

typedef long long ll;

static const ll MOD = 10000007LL;

static ll comb[64][64];
static ll cnt[64];

static ll powmod(ll base, ll exp) {
    ll res = 1 % MOD;
    base %= MOD;
    while (exp > 0) {
        if (exp & 1LL) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp >>= 1;
    }
    return res;
}

int main(void) {
    ll n;
    if (scanf("%lld", &n) != 1) return 0;

    for (int i = 0; i < 64; ++i) {
        comb[i][0] = 1;
        comb[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            comb[i][j] = comb[i - 1][j - 1] + comb[i - 1][j];
        }
    }

    int bitpos[64];
    int nbits = 0;
    for (int i = 62; i >= 0; --i) {
        if ((n >> i) & 1LL) bitpos[nbits++] = i;
    }

    int prefix_ones = 0;
    for (int idx = 0; idx < nbits; ++idx) {
        int p = bitpos[idx];
        // Numbers whose prefix above p equals n, bit p is forced to 0,
        // and the p lower bits are free: choose any j of them.
        for (int j = 0; j <= p; ++j) {
            cnt[prefix_ones + j] += comb[p][j];
        }
        ++prefix_ones;
    }
    cnt[prefix_ones] += 1;  // n itself
    cnt[0] -= 1;            // remove zero, the product starts at i = 1

    ll ans = 1 % MOD;
    for (int k = 1; k < 64; ++k) {
        if (cnt[k] > 0) ans = (ans * powmod((ll)k, cnt[k])) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
