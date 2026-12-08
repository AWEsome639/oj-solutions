// UOJ #450 【集训队作业2018】复读机
// answer = n! [x^n] ( sum_{j>=0} x^{jd}/(jd)! )^k  (mod 19491001)
//  d=1: k^n
//  d=2: 2^{-k} * sum_i C(k,i) (2i-k)^n
//  d=3: 3^{-k} * sum_{a+b+c=k} k!/(a!b!c!) * (a + b*w + c*w^2)^n,  w^2+w+1=0 in F_p
#include <cstdio>
#include <cstdlib>

typedef long long ll;

static const int P = 19491001;   // prime, P-1 = 2^3*3*5^3*73*89

static inline int mulmod(int a, int b) { return (int)((ll)a * (ll)b % P); }

static int powmod(int a, ll e) {
    a %= P; if (a < 0) a += P;
    int r = 1;
    while (e > 0) {
        if (e & 1) r = mulmod(r, a);
        a = mulmod(a, a);
        e >>= 1;
    }
    return r;
}

int main(void) {
    ll n;
    int k, d;
    if (scanf("%lld %d %d", &n, &k, &d) != 3) return 0;

    if (d == 1) { printf("%d\n", powmod(k % P, n)); return 0; }

    int m = k + 1;
    int *fact = (int *)malloc(sizeof(int) * (size_t)(m + 1));
    int *invf = (int *)malloc(sizeof(int) * (size_t)(m + 1));
    fact[0] = 1;
    for (int i = 1; i <= m; i++) fact[i] = mulmod(fact[i - 1], i);
    invf[m] = powmod(fact[m], P - 2);
    for (int i = m; i >= 1; i--) invf[i - 1] = mulmod(invf[i], i);

    int ans = 0;

    if (d == 2) {
        for (int i = 0; i <= k; i++) {
            int c = mulmod(fact[k], mulmod(invf[i], invf[k - i]));
            int lam = (int)(((ll)2 * i - k) % P);
            if (lam < 0) lam += P;
            if (lam == 0) continue;               // n >= 1
            int t = mulmod(c, powmod(lam, n));
            ans += t; if (ans >= P) ans -= P;
        }
        ans = mulmod(ans, powmod((P + 1) / 2, k)); // 2^{-k}
    } else {
        int w = 0;
        for (int g = 2; g < 1000; g++) {
            int t = powmod(g, (P - 1) / 3);
            if (t != 1) { w = t; break; }
        }
        for (int a = 0; a <= k; a++) {
            for (int b = 0; a + b <= k; b++) {
                int c = k - a - b;
                int coef = mulmod(fact[k], mulmod(invf[a], mulmod(invf[b], invf[c])));
                ll lam = (ll)(a - c) + (ll)(b - c) * w;   // w^2 = -1-w
                lam %= P; if (lam < 0) lam += P;
                int t = (lam == 0) ? 0 : mulmod(coef, powmod((int)lam, n));
                ans += t; if (ans >= P) ans -= P;
            }
        }
        ans = mulmod(ans, powmod(powmod(3, k), P - 2)); // 3^{-k}
    }

    printf("%d\n", ans);
    free(fact); free(invf);
    return 0;
}
