// LibreOJ #10211 「一本通 6.4 例 3」Sumdiv
// 求 A^B 的所有正约数之和 mod 9901，0 <= A,B <= 5*10^7。
// 做法：唯一分解 + 约数和公式 + 等比数列分治求和（不用模逆元，p=9901 时也正确）。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
static const ll MOD = 9901;

// base^exp mod 9901
ll mod_pow(ll base, ll exp) {
    base %= MOD;
    ll res = 1;
    while (exp > 0) {
        if (exp & 1LL) res = res * base % MOD;
        base = base * base % MOD;
        exp >>= 1;
    }
    return res;
}

// G(p,n) = 1 + p + ... + p^n (mod 9901), n >= 0
ll geo_sum(ll p, ll n) {
    if (n == 0) return 1;
    if (n & 1LL) {
        // G(2k+1) = G(k) * (1 + p^(k+1))
        ll k = n >> 1;
        return geo_sum(p, k) * ((1 + mod_pow(p, k + 1)) % MOD) % MOD;
    }
    // G(2k) = G(2k-1) + p^(2k)
    return (geo_sum(p, n - 1) + mod_pow(p, n)) % MOD;
}

int main() {
    ll A, B;
    if (scanf("%lld %lld", &A, &B) != 2) return 0;

    // 0^B (B>0) 的正约数和无定义；按空分解/空乘积约定输出 1（与 0^0=1 一致）。
    if (A == 0) {
        printf("1\n");
        return 0;
    }

    ll ans = 1;
    ll rest = A;
    // p*p <= rest：rest <= 5*10^7，p*p 最大约 5*10^7，long long 无溢出。
    for (ll p = 2; p * p <= rest; ++p) {
        if (rest % p != 0) continue;
        ll e = 0;
        while (rest % p == 0) {
            rest /= p;
            ++e;
        }
        // e <= 25，B <= 5*10^7，e*B <= 1.25*10^9，long long 安全。
        ans = ans * geo_sum(p % MOD, e * B) % MOD;
    }
    if (rest > 1) {
        ans = ans * geo_sum(rest % MOD, B) % MOD;
    }
    printf("%lld\n", ans);
    return 0;
}
