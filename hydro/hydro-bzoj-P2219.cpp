#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

/* BZOJ 2219 - The God of Number Theory
 * Count X in [0, 2K] with X^A = B (mod 2K+1).
 * m = 2K+1 is always odd, so only odd prime powers appear.
 * CRT: answer = product over p^e || m of (solution count mod p^e).
 * For an odd prime power the unit group is cyclic, so no BSGS is needed:
 * with phi = phi(p^e) and d = gcd(A, phi),
 *   d | L  <=>  B^(phi/d) = 1 (mod p^e)
 * where L is the discrete log of B base a primitive root. Count is 0 or d.
 */

static ll gcdll(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

static ll pmod(ll b, ll e, ll m) {
    if (m == 1) return 0;
    ll r = 1 % m;
    b %= m;
    while (e > 0) {
        if (e & 1LL) r = r * b % m;   /* both factors < m <= 1e9+1, product < 1.1e18, fits in long long */
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

static ll ipow(ll p, int k) {       /* p^k, result <= 1e9+1 guaranteed by caller */
    ll r = 1;
    for (int i = 0; i < k; i++) r *= p;
    return r;
}

/* solutions of y^A = b (mod p^e) with gcd(b,p)=1, p odd prime: either 0 or gcd(A,phi) */
static ll cntCoprime(ll p, int e, ll A, ll b) {
    ll q = ipow(p, e);
    ll phi = (q / p) * (p - 1);
    ll d = gcdll(A, phi);
    if (pmod(b % q, phi / d, q) == 1 % q) return d;
    return 0;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;

    const int LIM = 31624;          /* > sqrt(1e9+1) */
    vector<char> comp(LIM + 1, 0);
    vector<int> pr;
    pr.reserve(4000);
    for (int i = 2; i <= LIM; i++) {
        if (!comp[i]) {
            pr.push_back(i);
            if ((ll)i * i <= LIM)
                for (ll j = (ll)i * i; j <= LIM; j += i) comp[(int)j] = 1;
        }
    }

    vector<ll> P;
    vector<int> E;
    while (T--) {
        ll A, B, K;
        if (scanf("%lld %lld %lld", &A, &B, &K) != 3) break;
        ll m = 2 * K + 1;
        if (m <= 1) { printf("1\n"); continue; }
        if (A <= 0) {   /* constraints promise A >= 1, this is only a guard */
            printf("%lld\n", (B % m == 1 % m) ? m : 0);
            continue;
        }

        P.clear(); E.clear();
        ll t = m;
        for (size_t i = 0; i < pr.size(); i++) {
            ll p = pr[i];
            if (p * p > t) break;
            if (t % p == 0) {
                int e = 0;
                while (t % p == 0) { t /= p; e++; }
                P.push_back(p); E.push_back(e);
            }
        }
        if (t > 1) { P.push_back(t); E.push_back(1); }

        ll ans = 1;
        for (size_t i = 0; i < P.size(); i++) {
            ll p = P[i];
            int e = E[i];
            ll q = ipow(p, e);
            ll b = B % q;
            ll cnt;
            if (b == 0) {
                /* X^A = 0 (mod p^e) <=> A*v_p(X) >= e <=> v_p(X) >= ceil(e/A) */
                int k = (int)((e + A - 1) / A);
                cnt = ipow(p, e - k);
            } else {
                int v = 0;
                ll tt = b;
                while (tt % p == 0) { v++; tt /= p; }
                if (v == 0) {
                    cnt = cntCoprime(p, e, A, b);
                } else {
                    /* 0 < v_p(b) = v < e forces v = A * v_p(X) exactly */
                    if (v % (int)A != 0) {
                        cnt = 0;
                    } else {
                        int vx = v / (int)A;
                        ll b2 = b / ipow(p, v);
                        ll n = cntCoprime(p, e - v, A, b2);
                        cnt = n * ipow(p, v - vx);
                    }
                }
            }
            ans *= cnt;
            if (ans == 0) break;
        }
        printf("%lld\n", ans);
    }
    return 0;
}
