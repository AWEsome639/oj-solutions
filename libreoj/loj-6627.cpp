#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
typedef __int128 i128;
const int MAXV = 1000000;
static int spf[MAXV + 1];
static int pr[80000];
int main() {
    int pc = 0;
    for (int i = 2; i <= MAXV; i++) {
        if (!spf[i]) { spf[i] = i; pr[pc++] = i; }
        for (int j = 0; j < pc; j++) {
            long long x = (long long)i * pr[j];
            if (x > MAXV || pr[j] > spf[i]) break;
            spf[x] = pr[j];
        }
    }
    ll n;
    if (scanf("%lld", &n) != 1) return 0;
    ll ans = n;
    ll V = 0;
    while ((V + 1) * (V + 1) <= n) V++;
    int fac[10], nf;
    ll prod[130];
    int sgn[130];
    for (ll v = 2; v <= V; v++) {
        nf = 0;
        int t = (int)v;
        while (t > 1) {
            int p = spf[t];
            fac[nf++] = p;
            while (t % p == 0) t /= p;
        }
        ll u0 = (ll)((double)v * 0.6180339887498949);
        if (u0 < 1) u0 = 1;
        while (u0 < v && (i128)u0 * u0 + (i128)u0 * v <= (i128)v * v) u0++;
        while (u0 > 1 && (i128)(u0 - 1) * (u0 - 1) + (i128)(u0 - 1) * v > (i128)v * v) u0--;
        if (u0 > v - 1) continue;
        int lim = 1 << nf;
        prod[0] = 1; sgn[0] = 1;
        for (int m = 1; m < lim; m++) {
            int lb = m & (-m);
            int b = __builtin_ctz(lb);
            prod[m] = prod[m ^ lb] * fac[b];
            sgn[m] = -sgn[m ^ lb];
        }
        ll cnt = 0;
        for (int m = 0; m < lim; m++) {
            ll c = (v - 1) / prod[m] - (u0 - 1) / prod[m];
            cnt += sgn[m] * c;
        }
        ans += cnt * (n / (v * v));
    }
    printf("%lld\n", ans);
    return 0;
}
